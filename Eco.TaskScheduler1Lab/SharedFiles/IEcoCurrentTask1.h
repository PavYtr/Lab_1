#ifndef __I_ECO_CURRENT_TASK_1_H__
#define __I_ECO_CURRENT_TASK_1_H__

#include "IEcoTask1.h"

/* Расширение планировщика. VTbl IEcoTaskScheduler1 остаётся без изменений. */
static const UGUID IID_IEcoCurrentTask1 = {0x01, 0x10,
    {0x26, 0x12, 0x5E, 0x00, 0xB2, 0xEA, 0x4F, 0x76, 0x94, 0x57, 0x9B, 0xF4, 0xD2, 0x13, 0xCC, 0x08}};

typedef struct IEcoCurrentTask1* IEcoCurrentTask1Ptr_t;

typedef struct IEcoCurrentTask1VTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoCurrentTask1Ptr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoCurrentTask1Ptr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoCurrentTask1Ptr_t me);

    /* Текущая задача с AddRef. Вне задачи возвращает 0. */
    IEcoTask1* (ECOCALLMETHOD *get_CurrentTask)(IEcoCurrentTask1Ptr_t me);
} IEcoCurrentTask1VTbl;

interface IEcoCurrentTask1 {
    IEcoCurrentTask1VTbl* pVTbl;
} IEcoCurrentTask1;

#endif
