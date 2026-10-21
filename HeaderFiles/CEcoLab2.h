#ifndef C_ECO_LAB2_H
#define C_ECO_LAB2_H
#include "IEcoLab2.h"
#include "IEcoLab2Factory.h"
#include "IEcoHeapSort.h"
#include "IEcoSortAndSearch.h"
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoLab2 {
    IEcoLab2VTbl* lab2;
    IEcoHeapSortVTbl* heap;
    IEcoSortAndSearchVTbl* sort;
    IEcoCalculatorXVTbl* x;
    IEcoCalculatorYVTbl* y;
    uint32_t refs;
    IEcoMemoryAllocator1* memory;
    EcoLab2Config config;
    IEcoUnknown* aggregatedLab1;
    IEcoUnknown* aggregatedX;
    IEcoHeapSort* containedLab1;
    IEcoSortAndSearch* containedSort;
    IEcoCalculatorX* containedX;
    IEcoCalculatorY* containedY;
} CEcoLab2;

int16_t CEcoLab2_Create(IEcoUnknown* system, const EcoLab2Config* config,
                       const UGUID* iid, void** out);
#endif
