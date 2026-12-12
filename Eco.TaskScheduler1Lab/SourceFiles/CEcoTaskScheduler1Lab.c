/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * Статический планировщик шаблона с кооперативным переключением. */
#include "CEcoTaskScheduler1Lab.h"

#define MAX_STATIC_TASK_COUNT 3
#define STACK_WORDS 4096
#define CONTEXT_WORDS 22

static CEcoTaskScheduler1Lab_C761620F g_Scheduler;
static CEcoTask1Lab_C761620F g_Tasks[MAX_STATIC_TASK_COUNT];
static uint64_t g_Stacks[MAX_STATIC_TASK_COUNT][STACK_WORDS] __attribute__((aligned(16)));

extern void CEcoTaskScheduler1Lab_C761620F_TaskSwitchContext(uint64_t** pSaveSP, uint64_t* newSP);

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1Lab_AddRef(IEcoTaskScheduler1* me) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    return atomicincrement_int32_t(&pCMe->m_cRef);
}

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1Lab_Release(IEcoTaskScheduler1* me) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    uint32_t refs = atomicdecrement_int32_t(&pCMe->m_cRef);
    uint32_t i;
    if (refs == 0) {
        /* В том числе при ошибке создания второй задачи до Start. */
        for (i = 0; i < MAX_STATIC_TASK_COUNT; ++i) {
            if (g_Tasks[i].m_ready) {
                g_Tasks[i].m_ready = 0;
                g_Tasks[i].m_pVTblITask->Release((IEcoTask1*)&g_Tasks[i]);
            }
        }
        pCMe->m_pTaskList = 0;
    }
    return refs;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_QueryInterface(
        IEcoTaskScheduler1* me, const UGUID* riid, voidptr_t* ppv) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(riid, &IID_IEcoTaskScheduler1) || IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        *ppv = me;
    }
    else if (IsEqualUGUID(riid, &IID_IEcoCurrentTask1)) {
        *ppv = &pCMe->m_pVTblICurrent;
    }
    else {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}

/* Оба интерфейса принадлежат единственному планировщику из шаблона. */
static IEcoTaskScheduler1* SchedulerFromCurrent(IEcoCurrentTask1* me) {
    return (IEcoTaskScheduler1*)((byte_t*)me -
        __builtin_offsetof(CEcoTaskScheduler1Lab_C761620F, m_pVTblICurrent));
}

static int16_t ECOCALLMETHOD CEcoCurrentTask1_QueryInterface(
        IEcoCurrentTask1* me, const UGUID* riid, voidptr_t* ppv) {
    return CEcoTaskScheduler1Lab_QueryInterface(SchedulerFromCurrent(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoCurrentTask1_AddRef(IEcoCurrentTask1* me) {
    return CEcoTaskScheduler1Lab_AddRef(SchedulerFromCurrent(me));
}

static uint32_t ECOCALLMETHOD CEcoCurrentTask1_Release(IEcoCurrentTask1* me) {
    return CEcoTaskScheduler1Lab_Release(SchedulerFromCurrent(me));
}

static IEcoTask1* ECOCALLMETHOD CEcoCurrentTask1_get_CurrentTask(IEcoCurrentTask1* me) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)SchedulerFromCurrent(me);
    IEcoTask1* pITask = (IEcoTask1*)pCMe->m_pCurrent;
    if (pITask != 0) pITask->pVTbl->AddRef(pITask);
    return pITask;
}

static IEcoCurrentTask1VTbl g_CurrentVTbl = {
    CEcoCurrentTask1_QueryInterface, CEcoCurrentTask1_AddRef,
    CEcoCurrentTask1_Release, CEcoCurrentTask1_get_CurrentTask
};

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_Init(IEcoTaskScheduler1* me, IEcoInterfaceBus1* pIBus) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    if (me == 0 || pIBus == 0) return ERR_ECO_POINTER;
    pCMe->m_pTaskList = g_Tasks;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_InitWith(
        IEcoTaskScheduler1* me, IEcoInterfaceBus1* pIBus, voidptr_t heap, uint32_t size) {
    /* Как в шаблоне, задачи и их стеки выделены статически. */
    (void)heap;
    (void)size;
    return CEcoTaskScheduler1Lab_Init(me, pIBus);
}

int16_t CEcoTaskScheduler1Lab_C761620F_Yield(CEcoTask1Lab_C761620F* task) {
    if (task == 0 || task != g_Scheduler.m_pCurrent) return ERR_ECO_INVALIDARG;
    CEcoTaskScheduler1Lab_C761620F_TaskSwitchContext(&task->m_sp, g_Scheduler.m_sp);
    return ERR_ECO_SUCCESS;
}

/* Точка первого входа на собственном стеке задачи. */
static void TaskEntry(void) {
    CEcoTask1Lab_C761620F* task = g_Scheduler.m_pCurrent;
    task->pfunc(task->m_data);
    task->m_ready = 0;
    CEcoTaskScheduler1Lab_C761620F_Yield(task);
    __builtin_unreachable();
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_NewTask(IEcoTaskScheduler1* me,
        voidptr_t address, voidptr_t data, uint32_t stackSize, IEcoTask1** ppITask) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    CEcoTask1Lab_C761620F* task;
    uint32_t i;
    uint32_t j;
    if (ppITask == 0) return ERR_ECO_POINTER;
    *ppITask = 0;
    if (me == 0 || address == 0) return ERR_ECO_POINTER;
    if (pCMe->m_pTaskList == 0 || pCMe->m_pCurrent != 0) return ERR_ECO_FAIL;
    if (stackSize > sizeof(g_Stacks[0])) return ERR_ECO_INVALIDARG;
    for (i = 0; i < MAX_STATIC_TASK_COUNT; ++i) {
        task = &pCMe->m_pTaskList[i];
        if (task->m_cRef != 0) continue;
        task->m_pVTblITask = &g_x81A466F4C27540B1B33D0661E5470F1BVTbl_C761620F;
        task->m_cRef = 1; /* Ссылка планировщика до завершения задачи. */
        task->pfunc = (void (*)(voidptr_t))address;
        task->m_data = data;
        task->m_ready = 1;
        /* Кадр TaskSwitch.S располагается под верхней границей стека. */
        task->m_sp = &g_Stacks[i][STACK_WORDS - CONTEXT_WORDS];
        for (j = 0; j < CONTEXT_WORDS; ++j) task->m_sp[j] = 0;
        task->m_sp[11] = (uint64_t)TaskEntry; /* x30, смещение 88 */
        *ppITask = (IEcoTask1*)task;
        (*ppITask)->pVTbl->AddRef(*ppITask);
        return ERR_ECO_SUCCESS;
    }
    return ERR_ECO_OUTOFMEMORY;
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_Start(IEcoTaskScheduler1* me) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = (CEcoTaskScheduler1Lab_C761620F*)me;
    CEcoTask1Lab_C761620F* task;
    uint32_t i;
    bool_t running;
    if (me == 0 || pCMe->m_pTaskList == 0 || pCMe->m_pCurrent != 0) return ERR_ECO_FAIL;
    do {
        running = 0;
        for (i = 0; i < MAX_STATIC_TASK_COUNT; ++i) {
            task = &pCMe->m_pTaskList[i];
            if (!task->m_ready) continue;
            pCMe->m_pCurrent = task;
            CEcoTaskScheduler1Lab_C761620F_TaskSwitchContext(&pCMe->m_sp, task->m_sp);
            /* Сюда возвращает Yield после сохранения контекста задачи. */
            pCMe->m_pCurrent = 0;
            if (task->m_ready) running = 1;
            else task->m_pVTblITask->Release((IEcoTask1*)task);
        }
    } while (running);
    return ERR_ECO_SUCCESS;
}

/* В поставке нет блокировки задач и управления IRQ. Не подтверждаем
 * запросы, которые кооперативный режим выполнить не может. */
static int16_t ECOCALLMETHOD UnsupportedId(IEcoTaskScheduler1* me, uint16_t id) {
    (void)me;
    (void)id;
    return ERR_ECO_NOTIMPL;
}

static int16_t ECOCALLMETHOD UnsupportedInterrupt(IEcoTaskScheduler1* me, uint16_t id,
                                                   voidptr_t handler, int32_t flag) {
    (void)handler;
    (void)flag;
    return UnsupportedId(me, id);
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_Stop(IEcoTaskScheduler1* me) {
    (void)me;
    return ERR_ECO_NOTIMPL;
}

static IEcoTaskScheduler1VTbl g_SchedulerVTbl = {
    CEcoTaskScheduler1Lab_QueryInterface,
    CEcoTaskScheduler1Lab_AddRef,
    CEcoTaskScheduler1Lab_Release,
    CEcoTaskScheduler1Lab_Init,
    CEcoTaskScheduler1Lab_InitWith,
    CEcoTaskScheduler1Lab_NewTask,
    UnsupportedId, /* DeleteTask */
    UnsupportedId, /* SuspendTask */
    UnsupportedId, /* ResumeTask */
    UnsupportedInterrupt,
    UnsupportedId, /* UnRegisterInterrupt */
    CEcoTaskScheduler1Lab_Start,
    CEcoTaskScheduler1Lab_Stop
};

int16_t ECOCALLMETHOD createCEcoTaskScheduler1Lab_C761620F(
        voidptr_t system, voidptr_t outer, voidptr_t* ppv) {
    (void)system;
    (void)outer;
    g_Scheduler.m_pVTblIScheduler = &g_SchedulerVTbl;
    CEcoTaskScheduler1Lab_AddRef((IEcoTaskScheduler1*)&g_Scheduler);
    *ppv = &g_Scheduler;
    return ERR_ECO_SUCCESS;
}

int16_t ECOCALLMETHOD initCEcoTaskScheduler1Lab_C761620F(voidptr_t instance, voidptr_t system) {
    CEcoTaskScheduler1Lab_C761620F* pCMe = instance;
    (void)system;
    pCMe->m_pVTblICurrent = &g_CurrentVTbl;
    return ERR_ECO_SUCCESS;
}
