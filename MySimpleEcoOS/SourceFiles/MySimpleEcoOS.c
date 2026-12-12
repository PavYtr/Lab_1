/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * Вариант 30. Две задачи Eco OS конкурируют за один счётчик. */
#include "IdEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoIPCCMailbox1.h"
#include "IdEcoVFB1.h"
#include "IEcoVBIOS1Video.h"
#include "IdEcoTaskScheduler1Lab.h"
#include "IdEcoMutex1Lab.h"

#define ITERATIONS 1000
#define UART_DR (*(volatile uint32_t*)0x3F201000)
#define UART_FR (*(volatile uint32_t*)0x3F201018)
#define UART_CR (*(volatile uint32_t*)0x3F201030)

extern byte_t __heap_start__;
extern uint64_t idmap_dir[];

static IEcoVBIOS1Video* g_pIVideo;
static uint8_t g_row = 2;
static bool_t g_videoError;
static IEcoMutex1* g_pIMutex;
static IEcoMutex1* g_pISecond;

typedef struct Worker {
    IEcoTask1* task;
    uint32_t completed;
} Worker;

static Worker g_workers[2];
static volatile uint32_t g_count;
static volatile uint32_t g_inside;
static volatile uint32_t g_collisions;
static volatile uint32_t g_contended;
static volatile bool_t g_independent;
static volatile bool_t g_attempted;
static volatile bool_t g_blocked;
static volatile bool_t g_yieldError;

/* entry.S оставляет MMU выключенным. Для эксклюзивного доступа к ОЗУ
 * задаём Normal Shareable. Одна таблица L2 из startup.ld отображает
 * первый ГиБ блоками по 2 МиБ без изменения физических адресов. */
static void InitMemoryAttributes(void) {
    uint64_t i;
    uint64_t control;
    /* T0SZ = 34 (30 бит адреса), SH0 = Inner Shareable, TTBR1 отключён. */
    uint64_t tcr = 34UL | (3UL << 12) | (34UL << 16) | (1UL << 23) | (2UL << 30);
    for (i = 0; i < 512; ++i) {
        uint64_t addr = i << 21;
        uint64_t block = addr | (1UL << 10) | (3UL << 8) | 1UL; /* AF, SH, block */
        /* MAIR[0] = Normal NC, MAIR[1] = Device-nGnRnE для MMIO. */
        if (addr >= 0x3F000000) block |= (1UL << 2) | (3UL << 53);
        idmap_dir[i] = block;
    }
    __asm__ volatile (
        "dsb sy\n"
        "msr mair_el1, %1\n"
        "msr tcr_el1, %2\n"
        "msr ttbr0_el1, %3\n"
        "isb\n"
        "tlbi vmalle1\n"
        "dsb sy\n"
        "isb\n"
        "mrs %0, sctlr_el1\n"
        "orr %0, %0, #1\n"
        "msr sctlr_el1, %0\n"
        "isb"
        : "=&r"(control) : "r"(0x44UL), "r"(tcr), "r"(idmap_dir) : "memory");
}

static void Print(char_t* text, uint8_t color) {
    uint16_t len = 0;
    while (text[len] != 0) {
        while (UART_FR & 0x20) {}
        UART_DR = (byte_t)text[len++];
    }
    while (UART_FR & 0x20) {}
    UART_DR = '\n';
    if (g_pIVideo != 0) {
        if (g_pIVideo->pVTbl->WriteString(g_pIVideo, 0, 0, 4, g_row++, color, text, len) != 0) {
            g_videoError = 1;
        }
    }
}

static void PrintValue(const char_t* label, uint32_t value) {
    char_t line[64];
    char_t digits[10];
    uint32_t n = 0;
    uint32_t pos = 0;
    while (*label && pos < sizeof(line) - sizeof(digits) - 1) line[pos++] = *label++;
    do {
        digits[n++] = '0' + value % 10;
        value /= 10;
    } while (value != 0);
    while (n > 0) line[pos++] = digits[--n];
    line[pos] = 0;
    Print(line, CHARACTER_ATTRIBUTE_FORE_COLOR_WHITTE);
}

static void Increment(voidptr_t data) {
    Worker* worker = data;
    uint32_t i;
    uint32_t before;

    if (worker == &g_workers[1]) {
        /* Задача 1 уже держит первый мьютекс. Второй должен быть свободен. */
        g_pISecond->pVTbl->Lock(g_pISecond);
        g_independent = (g_inside == 1 && g_pISecond != g_pIMutex);
        g_pISecond->pVTbl->UnLock(g_pISecond);
        g_pIMutex->pVTbl->UnLock(g_pIMutex); /* Попытка чужого освобождения. */
        g_attempted = 1;
    }

    for (i = 0; i < ITERATIONS; ++i) {
        if (g_inside != 0) ++g_contended;
        g_pIMutex->pVTbl->Lock(g_pIMutex);
        if (++g_inside != 1) ++g_collisions;

        /* Намеренно переключаемся между чтением и записью. Если Lock
         * пропускает вторую задачу, возникнет потерянный инкремент. */
        before = g_count;
        if (worker->task->pVTbl->Yield(worker->task) != 0) g_yieldError = 1;
        if (worker == &g_workers[0] && i == 0) {
            g_blocked = (g_attempted && g_inside == 1 && g_workers[1].completed == 0);
        }
        g_count = before + 1;
        ++worker->completed;
        --g_inside;
        g_pIMutex->pVTbl->UnLock(g_pIMutex);
        if (worker->task->pVTbl->Yield(worker->task) != 0) g_yieldError = 1;
    }
}

static bool_t ShowResults(void) {
    bool_t ok = g_workers[0].completed == ITERATIONS && g_workers[1].completed == ITERATIONS
        && g_count == 2 * ITERATIONS && g_inside == 0 && g_collisions == 0
        && g_contended != 0 && g_blocked && g_independent && !g_yieldError;
    ++g_row;
    PrintValue("Task 1 increments     ", g_workers[0].completed);
    PrintValue("Task 2 increments     ", g_workers[1].completed);
    ++g_row;
    PrintValue("Contended attempts    ", g_contended);
    PrintValue("Overlapping entries   ", g_collisions);
    Print(g_blocked ? "Foreign UnLock ignored" : "FAIL foreign UnLock",
          g_blocked ? CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED);
    Print(g_independent ? "Second mutex independent" : "FAIL second mutex",
          g_independent ? CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN : CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED);
    ++g_row;
    PrintValue("Expected counter      ", 2 * ITERATIONS);
    PrintValue("Actual counter        ", g_count);
    ++g_row;
    return ok && !g_videoError;
}

int16_t EcoMain(IEcoUnknown* pIUnk) {
    IEcoInterfaceBus1* pIBus = 0;
    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    IEcoMemoryManager1* pIMgr = 0;
    IEcoTaskScheduler1* pIScheduler = 0;
    IEcoVFB1* pIVFB = 0;
    IEcoComponentFactory* pFactory = GetIEcoComponentFactoryPtr_00000000000000000000000042757331;
    ECO_VFB_1_SCREEN_MODE mode = {0};
    uint32_t i;
    int16_t result;
    bool_t ok = 0;
    char_t* stage = "FAIL interface bus";
    (void)pIUnk;

    InitMemoryAttributes();
    UART_CR |= (1U << 8) | 1U; /* PL011, TXE и UARTEN */
    Print("Eco OS / Raspberry Pi 3B / AArch64", CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_CYAN);
    result = pFactory->pVTbl->Alloc(pFactory, 0, 0, &IID_IEcoInterfaceBus1, (voidptr_t*)&pIBus);
    if (result != 0 || pIBus == 0) goto Release;

    stage = "FAIL memory manager";
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMemoryManager1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_0000000000000000000000004D656D31);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (voidptr_t*)&pIMemExt);
    if (result != 0 || pIMemExt == 0) goto Release;
    if (pIMemExt->pVTbl->set_Manager(pIMemExt, &CID_EcoMemoryManager1) != 0) goto Release;
    if (pIMemExt->pVTbl->set_ExpandPool(pIMemExt, 1) != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMemoryManager1, 0,
                                         &IID_IEcoMemoryManager1, (voidptr_t*)&pIMgr);
    if (result != 0 || pIMgr == 0) goto Release;
    if (pIMgr->pVTbl->Init(pIMgr, &__heap_start__, 0x080000) != 0) goto Release;

    stage = "FAIL Mailbox / VFB";
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoIPCCMailbox1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_F10BC39A4F2143CF8A1E104650A2C302);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoVFB1,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_939B1DCDB6404F7D9C072291AF252188);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoVFB1, 0, &IID_IEcoVFB1, (voidptr_t*)&pIVFB);
    if (result != 0 || pIVFB == 0) goto Release;
    if (pIVFB->pVTbl->get_Mode(pIVFB, &mode) != 0) goto Release;
    if (pIVFB->pVTbl->Create(pIVFB, 0, 0, mode.Width, mode.Height) != 0) goto Release;
    result = pIVFB->pVTbl->QueryInterface(pIVFB, &IID_IEcoVBIOS1Video, (voidptr_t*)&g_pIVideo);
    if (result != 0 || g_pIVideo == 0) goto Release;
    Print("Eco OS   /   Lab 4   /   ARM mutex   /   30", CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_CYAN);

    stage = "FAIL task scheduler";
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoTaskScheduler1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_902ABA722D34417BB714322CC761620F);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoTaskScheduler1Lab, 0,
                                         &IID_IEcoTaskScheduler1, (voidptr_t*)&pIScheduler);
    if (result != 0 || pIScheduler == 0) goto Release;
    if (pIScheduler->pVTbl->Init(pIScheduler, pIBus) != 0) goto Release;

    stage = "FAIL mutex factory";
    result = pIBus->pVTbl->RegisterComponent(pIBus, &CID_EcoMutex1Lab,
        (IEcoUnknown*)GetIEcoComponentFactoryPtr_2F48BBCBE4884CC08ECFC45990017215);
    if (result != 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMutex1Lab, 0,
                                         &IID_IEcoMutex1, (voidptr_t*)&g_pIMutex);
    if (result != 0 || g_pIMutex == 0) goto Release;
    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoMutex1Lab, 0,
                                         &IID_IEcoMutex1, (voidptr_t*)&g_pISecond);
    if (result != 0 || g_pISecond == 0 || g_pISecond == g_pIMutex) goto Release;

    stage = "FAIL NewTask / Start";
    for (i = 0; i < 2; ++i) {
        result = pIScheduler->pVTbl->NewTask(pIScheduler, Increment, &g_workers[i], 4096, &g_workers[i].task);
        if (result != 0 || g_workers[i].task == 0) goto Release;
    }
    if (g_workers[0].task == g_workers[1].task) goto Release;
    if (pIScheduler->pVTbl->Start(pIScheduler) != 0) goto Release;
    stage = "FAIL Lab4";
    ok = ShowResults();

Release:
    for (i = 0; i < 2; ++i) {
        IEcoTask1* task = g_workers[i].task;
        if (task != 0) task->pVTbl->Release(task);
    }
    if (g_pISecond != 0) g_pISecond->pVTbl->Release(g_pISecond);
    if (g_pIMutex != 0) g_pIMutex->pVTbl->Release(g_pIMutex);
    if (pIScheduler != 0) pIScheduler->pVTbl->Release(pIScheduler);
    Print(ok ? "PASS Lab4" : stage, ok ? CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_GREEN
                                     : CHARACTER_ATTRIBUTE_FORE_COLOR_LIGHT_RED);
    if (g_pIVideo != 0) {
        g_pIVideo->pVTbl->Release(g_pIVideo);
        g_pIVideo = 0;
    }
    if (pIVFB != 0) pIVFB->pVTbl->Release(pIVFB);
    if (pIMemExt != 0) pIMemExt->pVTbl->Release(pIMemExt);
    if (pIMgr != 0) pIMgr->pVTbl->Release(pIMgr);
    if (pIBus != 0) pIBus->pVTbl->Release(pIBus);
    Print("Eco OS idle", 0);
    for (;;) __asm__ volatile ("wfi");
}
