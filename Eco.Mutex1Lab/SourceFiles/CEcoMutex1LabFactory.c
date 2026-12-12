/* Eco.Lab4, Copyright (c) 2018 Vladimir Bashev. All rights reserved.
 * Адаптация статической фабрики для Eco OS. */
#include "CEcoMutex1Lab.h"
#include "CEcoMutex1LabFactory.h"

static int16_t ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_QueryInterface(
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

static uint32_t ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_AddRef(IEcoComponentFactory* me) {
    CEcoMutex1Lab_90017215Factory* pCMe = (CEcoMutex1Lab_90017215Factory*)me;
    return atomicincrement_int32_t(&pCMe->m_cRef);
}

static uint32_t ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_Release(IEcoComponentFactory* me) {
    CEcoMutex1Lab_90017215Factory* pCMe = (CEcoMutex1Lab_90017215Factory*)me;
    return atomicdecrement_int32_t(&pCMe->m_cRef);
}

static int16_t ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_Init(
        IEcoComponentFactory* me, IEcoUnknown* pISystem, voidptr_t pv) {
    CEcoMutex1Lab_90017215Factory* pCMe = (CEcoMutex1Lab_90017215Factory*)me;
    if (me == 0 || pISystem == 0 || pv == 0) return ERR_ECO_POINTER;
    return pCMe->m_pInitInstance(pv, pISystem);
}

static int16_t ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_Alloc(
        IEcoComponentFactory* me, IEcoUnknown* pISystem, IEcoUnknown* pOuter,
        const UGUID* riid, voidptr_t* ppv) {
    CEcoMutex1Lab_90017215Factory* pCMe = (CEcoMutex1Lab_90017215Factory*)me;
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

static char_t* ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_get_Name(IEcoComponentFactory* me) {
    return ((CEcoMutex1Lab_90017215Factory*)me)->m_Name;
}

static char_t* ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_get_Version(IEcoComponentFactory* me) {
    return ((CEcoMutex1Lab_90017215Factory*)me)->m_Version;
}

static char_t* ECOCALLMETHOD CEcoMutex1Lab_90017215Factory_get_Manufacturer(IEcoComponentFactory* me) {
    return ((CEcoMutex1Lab_90017215Factory*)me)->m_Manufacturer;
}

static IEcoComponentFactoryVTbl g_x2F48BBCBE4884CC08ECFC45990017215FactoryVTbl = {
    CEcoMutex1Lab_90017215Factory_QueryInterface,
    CEcoMutex1Lab_90017215Factory_AddRef,
    CEcoMutex1Lab_90017215Factory_Release,
    CEcoMutex1Lab_90017215Factory_Alloc,
    CEcoMutex1Lab_90017215Factory_Init,
    CEcoMutex1Lab_90017215Factory_get_Name,
    CEcoMutex1Lab_90017215Factory_get_Version,
    CEcoMutex1Lab_90017215Factory_get_Manufacturer
};

static CEcoMutex1Lab_90017215Factory g_x2F48BBCBE4884CC08ECFC45990017215Factory = {
    &g_x2F48BBCBE4884CC08ECFC45990017215FactoryVTbl, 1,
    createCEcoMutex1Lab_90017215, initCEcoMutex1Lab_90017215,
    "EcoMutex1Lab", "1.0.0.0", "PavYtr"
};

IEcoComponentFactory* GetIEcoComponentFactoryPtr_2F48BBCBE4884CC08ECFC45990017215 =
    (IEcoComponentFactory*)&g_x2F48BBCBE4884CC08ECFC45990017215Factory;
