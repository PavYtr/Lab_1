/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved. */
#include "CEcoTask1Lab.h"

static int16_t ECOCALLMETHOD CEcoTask1Lab_C761620F_QueryInterface(
        IEcoTask1* me, const UGUID* riid, voidptr_t* ppv) {
    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(riid, &IID_IEcoTask1) && !IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    *ppv = me;
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoTask1Lab_C761620F_AddRef(IEcoTask1* me) {
    CEcoTask1Lab_C761620F* task = (CEcoTask1Lab_C761620F*)me;
    return atomicincrement_int32_t(&task->m_cRef);
}

static uint32_t ECOCALLMETHOD CEcoTask1Lab_C761620F_Release(IEcoTask1* me) {
    CEcoTask1Lab_C761620F* task = (CEcoTask1Lab_C761620F*)me;
    return atomicdecrement_int32_t(&task->m_cRef);
}

static int16_t ECOCALLMETHOD CEcoTask1Lab_C761620F_Delay(IEcoTask1* me, double_t milliseconds) {
    (void)me;
    (void)milliseconds;
    return ERR_ECO_NOTIMPL;
}

static int16_t ECOCALLMETHOD CEcoTask1Lab_C761620F_Yield(IEcoTask1* me) {
    return CEcoTaskScheduler1Lab_C761620F_Yield((CEcoTask1Lab_C761620F*)me);
}

IEcoTask1VTbl g_x81A466F4C27540B1B33D0661E5470F1BVTbl_C761620F = {
    CEcoTask1Lab_C761620F_QueryInterface,
    CEcoTask1Lab_C761620F_AddRef,
    CEcoTask1Lab_C761620F_Release,
    CEcoTask1Lab_C761620F_Delay,
    CEcoTask1Lab_C761620F_Yield
};
