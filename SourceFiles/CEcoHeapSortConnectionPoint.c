/* Connection-point architecture adapted from Zzzpize/EcoLab1, lab3. */
#include "CEcoHeapSortConnectionPoint.h"
#include "CEcoHeapSortEnumConnections.h"

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_QueryInterface(/* in */ IEcoConnectionPointPtr_t me, /* in */ const UGUID* riid, /* out */ voidptr_t* ppv) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (ppv == 0) return ERR_ECO_POINTER;
    *ppv = 0;
    if (me == 0 || riid == 0) return ERR_ECO_POINTER;
    if ( IsEqualUGUID(riid, &IID_IEcoConnectionPoint) || IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblICP;
        pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
        return ERR_ECO_SUCCESS;
    }
    *ppv = 0;
    return ERR_ECO_NOINTERFACE;
}

static uint32_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_AddRef(/* in */ IEcoConnectionPointPtr_t me) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (me == 0 ) {
        return -1;
    }
    return pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
}

static uint32_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_Release(/* in */ IEcoConnectionPointPtr_t me) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (me == 0 ) {
        return -1;
    }
    return pCMe->m_pICPC->pVTbl->Release(pCMe->m_pICPC);
}

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_GetConnectionInterface(/* in */ IEcoConnectionPointPtr_t me, /* out */ UGUID* pIID) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (me == 0 || pIID == 0) {
        return ERR_ECO_POINTER;
    }
    *pIID = pCMe->m_iid;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_GetConnectionPointContainer(/* in */ IEcoConnectionPointPtr_t me, /* out */ IEcoConnectionPointContainerPtr_t* ppCPC) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (ppCPC == 0) return ERR_ECO_POINTER;
    *ppCPC = 0;
    if (me == 0) return ERR_ECO_POINTER;
    pCMe->m_pICPC->pVTbl->AddRef(pCMe->m_pICPC);
    *ppCPC = pCMe->m_pICPC;
    return ERR_ECO_SUCCESS;
}

/* Cookies are tokens, not list positions. Skip zero and live tokens on wrap. */
static uint32_t NextCookie(CEcoHeapSortConnectionPoint* me) {
    uint32_t i, count, candidate;
    EcoConnectionData* item;
    count = me->m_pSinkList->pVTbl->Count(me->m_pSinkList);
    if (count == (uint32_t)-1) return 0;
    candidate = me->m_cNextCookie;
    do {
        ++candidate;
        if (candidate == 0) ++candidate;
        for (i = 0; i < count; ++i) {
            item = (EcoConnectionData*)me->m_pSinkList->pVTbl->Item(me->m_pSinkList, i);
            if (item->cCookie == candidate) break;
        }
    } while (i != count);
    return candidate;
}

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_Advise(/* in */ IEcoConnectionPointPtr_t me, /* in */ IEcoUnknownPtr_t pUnkSink, /* out */ uint32_t* pcCookie) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;
    EcoConnectionData* pCD = 0;
    IEcoUnknown* pISink = 0;
    int16_t result = 0;
    uint32_t cookie, count;

    if (pcCookie == 0) return ERR_ECO_POINTER;
    *pcCookie = 0;
    if (me == 0 || pUnkSink == 0) return ERR_ECO_POINTER;
    cookie = NextCookie(pCMe);
    if (cookie == 0) return ERR_ECO_OUTOFMEMORY;

    result = pUnkSink->pVTbl->QueryInterface(pUnkSink, &pCMe->m_iid, (voidptr_t*)&pISink);
    if (result != 0 || pISink == 0) {
        return ERR_ECO_NOINTERFACE;
    }

    pCD = (EcoConnectionData*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, sizeof(EcoConnectionData));
    if (pCD == 0) {
        pISink->pVTbl->Release(pISink);
        return ERR_ECO_OUTOFMEMORY;
    }
    pCD->pUnk = pISink;
    pCD->cCookie = cookie;
    count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
    pCMe->m_pSinkList->pVTbl->Add(pCMe->m_pSinkList, pCD);
    /* IEcoList1.Add returns an index, not an Eco status. Verify insertion. */
    if (pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList) != count + 1) {
        pISink->pVTbl->Release(pISink);
        pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
        return ERR_ECO_OUTOFMEMORY;
    }
    pCMe->m_cNextCookie = cookie;
    *pcCookie = pCD->cCookie;
    return ERR_ECO_SUCCESS;
}

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_Unadvise(/* in */ IEcoConnectionPointPtr_t me, /* in */ uint32_t cCookie) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;
    EcoConnectionData* pCD = 0;
    uint32_t count = 0;
    uint32_t i = 0;

    if (me == 0 ) {
        return ERR_ECO_POINTER;
    }

    count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
    for (i = 0; i < count; i++) {
        pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, i);
        if (pCD != 0 && pCD->cCookie == cCookie) {
            pCMe->m_pSinkList->pVTbl->RemoveAt(pCMe->m_pSinkList, i);
            pCD->pUnk->pVTbl->Release(pCD->pUnk);
            pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCD);
            return ERR_ECO_SUCCESS;
        }
    }
    return ERR_ECO_VALUE_NOT_FOUND;
}

static int16_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_EnumConnections(/* in */ IEcoConnectionPointPtr_t me, /* out */ IEcoEnumConnectionsPtr_t* ppEnum) {
    CEcoHeapSortConnectionPoint* pCMe = (CEcoHeapSortConnectionPoint*)me;

    if (ppEnum == 0) return ERR_ECO_POINTER;
    *ppEnum = 0;
    if (me == 0) return ERR_ECO_POINTER;
    return createCEcoHeapSortEnumConnections(pCMe->m_pIMem, pCMe->m_pSinkList, 0, 0, ppEnum);
}

IEcoConnectionPointVTbl g_CEcoHeapSortConnectionPointVTbl = {
    CEcoHeapSortConnectionPoint_QueryInterface,
    CEcoHeapSortConnectionPoint_AddRef,
    CEcoHeapSortConnectionPoint_Release,
    CEcoHeapSortConnectionPoint_GetConnectionInterface,
    CEcoHeapSortConnectionPoint_GetConnectionPointContainer,
    CEcoHeapSortConnectionPoint_Advise,
    CEcoHeapSortConnectionPoint_Unadvise,
    CEcoHeapSortConnectionPoint_EnumConnections
};

uint32_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_Count(/* in */ CEcoHeapSortConnectionPoint* pCMe) {
    if (pCMe == 0 || pCMe->m_pSinkList == 0) {
        return 0;
    }
    return pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
}

int16_t ECOCALLMETHOD createCEcoHeapSortConnectionPoint(/* in */ IEcoMemoryAllocator1* pIMem, /* in */ IEcoInterfaceBus1* pIBus, /* in */ IEcoConnectionPointContainer* pICPC, /* in */ const UGUID* riid, /* out */ CEcoHeapSortConnectionPoint** ppCP) {
    CEcoHeapSortConnectionPoint* pCMe = 0;
    IEcoList1* pIList = 0;
    int16_t result = 0;

    if (ppCP == 0) return ERR_ECO_POINTER;
    *ppCP = 0;
    if (pIMem == 0 || pIBus == 0 || pICPC == 0 || riid == 0) return ERR_ECO_POINTER;

    result = pIBus->pVTbl->QueryComponent(pIBus, &CID_EcoList1, 0, &IID_IEcoList1, (voidptr_t*)&pIList);
    if (result != 0 || pIList == 0) {
        return ERR_ECO_COMPONENT_NOTFOUND;
    }

    pCMe = (CEcoHeapSortConnectionPoint*)pIMem->pVTbl->Alloc(pIMem, sizeof(CEcoHeapSortConnectionPoint));
    if (pCMe == 0) {
        pIList->pVTbl->Release(pIList);
        return ERR_ECO_OUTOFMEMORY;
    }

    pCMe->m_pVTblICP = &g_CEcoHeapSortConnectionPointVTbl;
    /* The parent owns this allocation, without an owning CP interface reference.
     * External AddRef/Release calls retain/release the parent (and its controller).
     * Thus there is no cycle and a held CP always has a live parent. */
    pCMe->m_pICPC = pICPC;
    pCMe->m_iid = *riid;
    pCMe->m_cNextCookie = 0;
    pCMe->m_pSinkList = pIList;
    pIMem->pVTbl->AddRef(pIMem);
    pCMe->m_pIMem = pIMem;

    *ppCP = pCMe;
    return ERR_ECO_SUCCESS;
}

void ECOCALLMETHOD deleteCEcoHeapSortConnectionPoint(/* in */ CEcoHeapSortConnectionPoint* pCMe) {
    IEcoMemoryAllocator1* pIMem = 0;
    EcoConnectionData* pCD = 0;
    uint32_t count = 0;
    uint32_t i = 0;

    if (pCMe == 0) {
        return;
    }
    pIMem = pCMe->m_pIMem;
    count = pCMe->m_pSinkList->pVTbl->Count(pCMe->m_pSinkList);
    for (i = 0; i < count; i++) {
        pCD = (EcoConnectionData*)pCMe->m_pSinkList->pVTbl->Item(pCMe->m_pSinkList, i);
        if (pCD != 0) {
            pCD->pUnk->pVTbl->Release(pCD->pUnk);
            pIMem->pVTbl->Free(pIMem, pCD);
        }
    }
    pCMe->m_pSinkList->pVTbl->Clear(pCMe->m_pSinkList);
    pCMe->m_pSinkList->pVTbl->Release(pCMe->m_pSinkList);
    pIMem->pVTbl->Free(pIMem, pCMe);
    pIMem->pVTbl->Release(pIMem);
}
