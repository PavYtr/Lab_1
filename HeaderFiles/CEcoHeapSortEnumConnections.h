/* Connection-point architecture adapted from Zzzpize/EcoLab1, lab3. */
#ifndef __C_ECOHEAPSORT_ENUM_CONNECTIONS_H__
#define __C_ECOHEAPSORT_ENUM_CONNECTIONS_H__

#include "IEcoEnumConnections.h"
#include "IEcoList1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoHeapSortEnumConnections* CEcoHeapSortEnumConnectionsPtr_t;

typedef struct CEcoHeapSortEnumConnections {

    IEcoEnumConnectionsVTbl* m_pVTblIEC;

    uint32_t m_cRef;
    EcoConnectionData* m_pData;
    uint32_t m_cCount;
    uint32_t m_cIndex;
    IEcoMemoryAllocator1* m_pIMem;

} CEcoHeapSortEnumConnections;

int16_t ECOCALLMETHOD createCEcoHeapSortEnumConnections(/* in */ IEcoMemoryAllocator1* pIMem, /* in */ IEcoList1* pIList, /* in */ const EcoConnectionData* pData, /* in */ uint32_t count, /* out */ IEcoEnumConnections** ppEnum);

#endif
