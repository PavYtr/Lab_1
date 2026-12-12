/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_ECO_TASK_1_LAB_H__
#define __C_ECO_TASK_1_LAB_H__

#include "IEcoTask1.h"

typedef struct CEcoTask1Lab_C761620F {
    IEcoTask1VTbl* m_pVTblITask;
    uint32_t m_cRef;
    uint64_t* m_sp;
    void (*pfunc)(voidptr_t);
    voidptr_t m_data;
    bool_t m_ready;
} CEcoTask1Lab_C761620F;

extern IEcoTask1VTbl g_x81A466F4C27540B1B33D0661E5470F1BVTbl_C761620F;
int16_t CEcoTaskScheduler1Lab_C761620F_Yield(CEcoTask1Lab_C761620F* task);

#endif
