/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#ifndef __C_ECO_MUTEX_1_LAB_H__
#define __C_ECO_MUTEX_1_LAB_H__

#include "IEcoMutex1.h"
#include "IEcoCurrentTask1.h"

typedef struct CEcoMutex1Lab_90017215 {
    IEcoMutex1VTbl* m_pVTblIMutex;
    uint32_t m_cRef;
    bool_t m_inUse;
    IEcoCurrentTask1* m_pICurrent;
    IEcoTask1* m_pIOwner;
} CEcoMutex1Lab_90017215;

int16_t ECOCALLMETHOD createCEcoMutex1Lab_90017215(voidptr_t system, voidptr_t outer, voidptr_t* ppv);
int16_t ECOCALLMETHOD initCEcoMutex1Lab_90017215(voidptr_t instance, voidptr_t system);

#endif
