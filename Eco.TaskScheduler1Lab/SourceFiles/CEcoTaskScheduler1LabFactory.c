/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * Адаптация статической фабрики для Eco OS. */
#include "CEcoTaskScheduler1Lab.h"
#include "CEcoTaskScheduler1LabFactory.h"

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_QueryInterface(
        IEcoComponentFactory* me, const UGUID* riid, voidptr_t* ppv) {
    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(riid, &IID_IEcoComponentFactory) && !IsEqualUGUID(riid, &IID_IEcoUnknown)) {
        return ERR_ECO_NOINTERFACE;
    }
    me->pVTbl->AddRef(me);
    *ppv = me;
    return ERR_ECO_SUCCESS;
}

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_AddRef(IEcoComponentFactory* me) {
    CEcoTaskScheduler1Lab_C761620FFactory* pCMe = (CEcoTaskScheduler1Lab_C761620FFactory*)me;
    return atomicincrement_int32_t(&pCMe->m_cRef);
}

static uint32_t ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_Release(IEcoComponentFactory* me) {
    CEcoTaskScheduler1Lab_C761620FFactory* pCMe = (CEcoTaskScheduler1Lab_C761620FFactory*)me;
    return atomicdecrement_int32_t(&pCMe->m_cRef);
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_Init(
        IEcoComponentFactory* me, IEcoUnknown* pISystem, voidptr_t pv) {
    CEcoTaskScheduler1Lab_C761620FFactory* pCMe = (CEcoTaskScheduler1Lab_C761620FFactory*)me;
    if (me == 0 || pISystem == 0 || pv == 0) return ERR_ECO_POINTER;
    return pCMe->m_pInitInstance(pv, pISystem);
}

static int16_t ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_Alloc(
        IEcoComponentFactory* me, IEcoUnknown* pISystem, IEcoUnknown* pOuter,
        const UGUID* riid, voidptr_t* ppv) {
    CEcoTaskScheduler1Lab_C761620FFactory* pCMe = (CEcoTaskScheduler1Lab_C761620FFactory*)me;
    IEcoUnknown* pIUnk = 0;
    int16_t result;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || pISystem == 0 || riid == 0) return ERR_ECO_POINTER;
    if (pOuter != 0) return ERR_ECO_NOAGGREGATION;

    result = pCMe->m_pInstance(pISystem, pOuter, (voidptr_t*)&pIUnk);
    if (result != 0) return result;
    result = me->pVTbl->Init(me, pISystem, pIUnk);
    if (result == 0) {
        result = pIUnk->pVTbl->QueryInterface(pIUnk, riid, ppv);
    }
    pIUnk->pVTbl->Release(pIUnk);
    return result;
}

static char_t* ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_get_Name(IEcoComponentFactory* me) {
    return ((CEcoTaskScheduler1Lab_C761620FFactory*)me)->m_Name;
}

static char_t* ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_get_Version(IEcoComponentFactory* me) {
    return ((CEcoTaskScheduler1Lab_C761620FFactory*)me)->m_Version;
}

static char_t* ECOCALLMETHOD CEcoTaskScheduler1Lab_C761620FFactory_get_Manufacturer(IEcoComponentFactory* me) {
    return ((CEcoTaskScheduler1Lab_C761620FFactory*)me)->m_Manufacturer;
}

static IEcoComponentFactoryVTbl g_x902ABA722D34417BB714322CC761620FFactoryVTbl = {
    CEcoTaskScheduler1Lab_C761620FFactory_QueryInterface,
    CEcoTaskScheduler1Lab_C761620FFactory_AddRef,
    CEcoTaskScheduler1Lab_C761620FFactory_Release,
    CEcoTaskScheduler1Lab_C761620FFactory_Alloc,
    CEcoTaskScheduler1Lab_C761620FFactory_Init,
    CEcoTaskScheduler1Lab_C761620FFactory_get_Name,
    CEcoTaskScheduler1Lab_C761620FFactory_get_Version,
    CEcoTaskScheduler1Lab_C761620FFactory_get_Manufacturer
};

static CEcoTaskScheduler1Lab_C761620FFactory g_x902ABA722D34417BB714322CC761620FFactory = {
    &g_x902ABA722D34417BB714322CC761620FFactoryVTbl, 1,
    createCEcoTaskScheduler1Lab_C761620F, initCEcoTaskScheduler1Lab_C761620F,
    "EcoTaskScheduler1Lab", "1.0.0.0", "PavYtr"
};

IEcoComponentFactory* GetIEcoComponentFactoryPtr_902ABA722D34417BB714322CC761620F =
    (IEcoComponentFactory*)&g_x902ABA722D34417BB714322CC761620FFactory;
