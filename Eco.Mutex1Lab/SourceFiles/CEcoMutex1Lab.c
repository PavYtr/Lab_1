/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * Вариант 30. Мьютекс для задач Eco OS на AArch64. */
#include "CEcoMutex1Lab.h"
#include "IEcoSystem1.h"
#include "IdEcoTaskScheduler1Lab.h"

/* Статический пул Eco OS. Каждая запись имеет свой выровненный указатель
 * владельца. Освобождённая запись доступна после завершения Release. */
#define MAX_STATIC_MUTEX_COUNT 4
static CEcoMutex1Lab_90017215 g_Mutexes[MAX_STATIC_MUTEX_COUNT];

static int16_t ECOCALLMETHOD CEcoMutex1Lab_90017215_QueryInterface(
        IEcoMutex1* me, const UGUID* riid, voidptr_t* ppv) {
    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(riid, &IID_IEcoMutex1) && !IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    *ppv = me;
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoMutex1Lab_90017215_AddRef(IEcoMutex1* me) {
    CEcoMutex1Lab_90017215* pCMe = (CEcoMutex1Lab_90017215*)me;
    return atomicincrement_int32_t(&pCMe->m_cRef);
}

static uint32_t ECOCALLMETHOD CEcoMutex1Lab_90017215_Release(IEcoMutex1* me) {
    CEcoMutex1Lab_90017215* pCMe = (CEcoMutex1Lab_90017215*)me;
    uint32_t refs = atomicdecrement_int32_t(&pCMe->m_cRef);
    if (refs == 0) {
        if (pCMe->m_pIOwner != 0) pCMe->m_pIOwner->pVTbl->Release(pCMe->m_pIOwner);
        if (pCMe->m_pICurrent != 0) pCMe->m_pICurrent->pVTbl->Release(pCMe->m_pICurrent);
        pCMe->m_pIOwner = 0;
        pCMe->m_pICurrent = 0;
        __atomic_clear(&pCMe->m_inUse, __ATOMIC_RELEASE);
    }
    return refs;
}

static void ECOCALLMETHOD CEcoMutex1Lab_90017215_Lock(IEcoMutex1* me) {
    CEcoMutex1Lab_90017215* pCMe = (CEcoMutex1Lab_90017215*)me;
    IEcoTask1* pITask = pCMe->m_pICurrent->pVTbl->get_CurrentTask(pCMe->m_pICurrent);
    IEcoTask1* pIOwner;
    uint32_t status;

    /* Lock имеет тип void. Возвращаться без владения нельзя. */
    if (pITask == 0) __builtin_trap();
    for (;;) {
        /* Одно поле хранит и признак занятости, и владельца.
         * При срыве STXR повторяем попытку. При занятом мьютексе
         * снимаем резервирование перед передачей управления. */
        __asm__ volatile (
            "1: ldaxr %0, [%2]\n"
            "   cbnz  %0, 2f\n"
            "   stxr  %w1, %3, [%2]\n"
            "   cbnz  %w1, 1b\n"
            "   b     3f\n"
            "2: clrex\n"
            "3:"
            : "=&r"(pIOwner), "=&r"(status)
            : "r"(&pCMe->m_pIOwner), "r"(pITask)
            : "memory");

        if (pIOwner == 0) return; /* Мьютекс сохраняет ссылку на задачу. */
        if (pIOwner == pITask) {
            /* Повторный Lock ничего не меняет. Вложенность не учитывается. */
            pITask->pVTbl->Release(pITask);
            return;
        }
        if (pITask->pVTbl->Yield(pITask) != 0) __builtin_trap();
    }
}

static void ECOCALLMETHOD CEcoMutex1Lab_90017215_UnLock(IEcoMutex1* me) {
    CEcoMutex1Lab_90017215* pCMe = (CEcoMutex1Lab_90017215*)me;
    IEcoTask1* pITask = pCMe->m_pICurrent->pVTbl->get_CurrentTask(pCMe->m_pICurrent);
    if (pITask == 0) return;

    /* Только владелец может заменить свой указатель нулём.
     * STLR публикует все изменения критической секции до освобождения. */
    if (__atomic_load_n(&pCMe->m_pIOwner, __ATOMIC_RELAXED) == pITask) {
        __asm__ volatile ("stlr xzr, [%0]" :: "r"(&pCMe->m_pIOwner) : "memory");
        pITask->pVTbl->Release(pITask); /* Ссылка из Lock. */
    }
    pITask->pVTbl->Release(pITask); /* Ссылка из get_CurrentTask. */
}

static IEcoMutex1VTbl g_xDD292B8D750B4A3CBB8D316D609A398AVTbl_90017215 = {
    CEcoMutex1Lab_90017215_QueryInterface,
    CEcoMutex1Lab_90017215_AddRef,
    CEcoMutex1Lab_90017215_Release,
    CEcoMutex1Lab_90017215_Lock,
    CEcoMutex1Lab_90017215_UnLock
};

static int16_t GetBus(IEcoUnknown* pIUnk, IEcoInterfaceBus1** ppIBus) {
    IEcoSystem1* pISys = 0;
    int16_t result = pIUnk->pVTbl->QueryInterface(pIUnk, &GID_IEcoSystem, (voidptr_t*)&pISys);
    if (result != 0 || pISys == 0) return ERR_ECO_NOSYSTEM;
    result = pISys->pVTbl->QueryInterface(pISys, &IID_IEcoInterfaceBus1, (voidptr_t*)ppIBus);
    pISys->pVTbl->Release(pISys);
    if (result != 0 || *ppIBus == 0) return ERR_ECO_NOBUS;
    return ERR_ECO_SUCCESS;
}

int16_t ECOCALLMETHOD createCEcoMutex1Lab_90017215(voidptr_t system, voidptr_t outer, voidptr_t* ppv) {
    uint32_t i;
    (void)system;
    (void)outer;
    for (i = 0; i < MAX_STATIC_MUTEX_COUNT; ++i) {
        CEcoMutex1Lab_90017215* pCMe = &g_Mutexes[i];
        if (__atomic_test_and_set(&pCMe->m_inUse, __ATOMIC_ACQUIRE)) continue;
        pCMe->m_pVTblIMutex = &g_xDD292B8D750B4A3CBB8D316D609A398AVTbl_90017215;
        pCMe->m_cRef = 1;
        pCMe->m_pICurrent = 0;
        pCMe->m_pIOwner = 0;
        *ppv = pCMe;
        return ERR_ECO_SUCCESS;
    }
    return ERR_ECO_OUTOFMEMORY;
}

int16_t ECOCALLMETHOD initCEcoMutex1Lab_90017215(voidptr_t instance, voidptr_t system) {
    CEcoMutex1Lab_90017215* pCMe = instance;
    IEcoInterfaceBus1* pIBus = 0;
    int16_t result;
    if (pCMe->m_pICurrent != 0) return ERR_ECO_SUCCESS;
    result = GetBus(system, &pIBus);
    if (result != 0) return result;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTaskScheduler1Lab, 0,
                                         &IID_IEcoCurrentTask1, (voidptr_t*)&pCMe->m_pICurrent);
    pIBus->pVTbl->Release(pIBus);
    if (result != 0) return result;
    if (pCMe->m_pICurrent == 0) return ERR_ECO_NOINTERFACE;
    return ERR_ECO_SUCCESS;
}
