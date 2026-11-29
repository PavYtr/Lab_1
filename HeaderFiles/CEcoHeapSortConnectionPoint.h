/* Connection-point architecture adapted from Zzzpize/EcoLab1, lab3. */
#ifndef __C_ECOHEAPSORT_CONNECTION_POINT_H__
#define __C_ECOHEAPSORT_CONNECTION_POINT_H__

#include "IEcoConnectionPoint.h"
#include "IEcoConnectionPointContainer.h"
#include "IEcoEnumConnections.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoList1.h"
#include "IdEcoList1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoHeapSortConnectionPoint* CEcoHeapSortConnectionPointPtr_t;

typedef struct CEcoHeapSortConnectionPoint {

    IEcoConnectionPointVTbl* m_pVTblICP;

    IEcoConnectionPointContainer* m_pICPC;
    UGUID m_iid;
    uint32_t m_cNextCookie;
    IEcoList1* m_pSinkList;
    IEcoMemoryAllocator1* m_pIMem;

} CEcoHeapSortConnectionPoint;

int16_t ECOCALLMETHOD createCEcoHeapSortConnectionPoint(/* in */ IEcoMemoryAllocator1* pIMem, /* in */ IEcoInterfaceBus1* pIBus, /* in */ IEcoConnectionPointContainer* pICPC, /* in */ const UGUID* riid, /* out */ CEcoHeapSortConnectionPoint** ppCP);
void ECOCALLMETHOD deleteCEcoHeapSortConnectionPoint(/* in */ CEcoHeapSortConnectionPoint* pCMe);
uint32_t ECOCALLMETHOD CEcoHeapSortConnectionPoint_Count(/* in */ CEcoHeapSortConnectionPoint* pCMe);

#endif
