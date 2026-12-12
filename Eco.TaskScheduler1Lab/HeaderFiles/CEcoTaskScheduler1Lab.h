/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_ECO_TASK_SCHEDULER_1_LAB_H__
#define __C_ECO_TASK_SCHEDULER_1_LAB_H__

#include "IEcoTaskScheduler1.h"
#include "IEcoCurrentTask1.h"
#include "CEcoTask1Lab.h"

typedef struct CEcoTaskScheduler1Lab_C761620F {
    IEcoTaskScheduler1VTbl* m_pVTblIScheduler;
    IEcoCurrentTask1VTbl* m_pVTblICurrent;
    uint32_t m_cRef;
    CEcoTask1Lab_C761620F* m_pTaskList;
    CEcoTask1Lab_C761620F* m_pCurrent;
    uint64_t* m_sp;
} CEcoTaskScheduler1Lab_C761620F;

int16_t ECOCALLMETHOD createCEcoTaskScheduler1Lab_C761620F(voidptr_t system, voidptr_t outer, voidptr_t* ppv);
int16_t ECOCALLMETHOD initCEcoTaskScheduler1Lab_C761620F(voidptr_t instance, voidptr_t system);

#endif
