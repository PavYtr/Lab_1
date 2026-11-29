/* Connection-point architecture adapted from Zzzpize/EcoLab1, lab3. */
#ifndef __C_ECOHEAPSORT_ENUM_CONNECTION_POINTS_H__
#define __C_ECOHEAPSORT_ENUM_CONNECTION_POINTS_H__

#include "IEcoEnumConnectionPoints.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoHeapSortEnumConnectionPoints* CEcoHeapSortEnumConnectionPointsPtr_t;

typedef struct CEcoHeapSortEnumConnectionPoints {

    IEcoEnumConnectionPointsVTbl* m_pVTblIECP;

    uint32_t m_cRef;
    IEcoConnectionPoint** m_ppCP;
    uint32_t m_cCount;
    uint32_t m_cIndex;
    IEcoMemoryAllocator1* m_pIMem;

} CEcoHeapSortEnumConnectionPoints;

int16_t ECOCALLMETHOD createCEcoHeapSortEnumConnectionPoints(/* in */ IEcoMemoryAllocator1* pIMem, /* in */ IEcoConnectionPoint** ppCP, /* in */ uint32_t count, /* in */ uint32_t index, /* out */ IEcoEnumConnectionPoints** ppEnum);

#endif
