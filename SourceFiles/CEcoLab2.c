#include "CEcoLab2.h"
#include "CEcoACOMServices.h"
#include "IdEcoHeapSort.h"
#include "IdEcoCalculatorB.h"
#include <stddef.h>

#define FROM(me, field) ((CEcoLab2*)((unsigned char*)(me) - offsetof(CEcoLab2, field)))

static void Delete(CEcoLab2* object) {
    IEcoMemoryAllocator1* memory = object->memory;
    if (object->containedSort != 0) object->containedSort->pVTbl->Release(object->containedSort);
    if (object->containedLab1 != 0) object->containedLab1->pVTbl->Release(object->containedLab1);
    if (object->containedX != 0) object->containedX->pVTbl->Release(object->containedX);
    if (object->containedY != 0) object->containedY->pVTbl->Release(object->containedY);
    /* Aggregates are held exclusively through their nondelegating unknowns.
     * Public aggregate pointers are returned directly and never cached here. */
    if (object->aggregatedX != 0) object->aggregatedX->pVTbl->Release(object->aggregatedX);
    if (object->aggregatedLab1 != 0) object->aggregatedLab1->pVTbl->Release(object->aggregatedLab1);
    memory->pVTbl->Free(memory, object);
    memory->pVTbl->Release(memory);
}
static uint32_t AddRef(CEcoLab2* object) { return ++object->refs; }
static uint32_t Release(CEcoLab2* object) {
    if (--object->refs == 0) { Delete(object); return 0; }
    return object->refs;
}
static int16_t Query(CEcoLab2* object, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (object == 0 || iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown) || IsEqualUGUID(iid, &IID_IEcoLab2))
        *out = &object->lab2;
    else if (IsEqualUGUID(iid, &IID_IEcoHeapSort) || IsEqualUGUID(iid, &IID_IEcoSortAndSearch)) {
        if (object->aggregatedLab1 != 0)
            return object->aggregatedLab1->pVTbl->QueryInterface(object->aggregatedLab1, iid, out);
        if (IsEqualUGUID(iid, &IID_IEcoHeapSort)) *out = &object->heap;
        else *out = &object->sort;
    }
    else if (IsEqualUGUID(iid, &IID_IEcoCalculatorX)) {
        if (object->aggregatedX != 0)
            return object->aggregatedX->pVTbl->QueryInterface(object->aggregatedX, iid, out);
        *out = &object->x;
    }
    else if (IsEqualUGUID(iid, &IID_IEcoCalculatorY)) *out = &object->y;
    else return ERR_ECO_NOINTERFACE;
    AddRef(object);
    return ERR_ECO_SUCCESS;
}

#define UNKNOWN_METHODS(prefix, type, field) \
static int16_t ECOCALLMETHOD prefix##Query(type* me, const UGUID* iid, void** out) { \
    if (me == 0) { if (out != 0) *out = 0; return ERR_ECO_POINTER; } \
    return Query(FROM(me, field), iid, out); \
} \
static uint32_t ECOCALLMETHOD prefix##AddRef(type* me) { \
    return me == 0 ? (uint32_t)-1 : AddRef(FROM(me, field)); \
} \
static uint32_t ECOCALLMETHOD prefix##Release(type* me) { \
    return me == 0 ? (uint32_t)-1 : Release(FROM(me, field)); \
}
UNKNOWN_METHODS(Lab, IEcoLab2, lab2)
UNKNOWN_METHODS(Heap, IEcoHeapSort, heap)
UNKNOWN_METHODS(Sort, IEcoSortAndSearch, sort)
UNKNOWN_METHODS(X, IEcoCalculatorX, x)
UNKNOWN_METHODS(Y, IEcoCalculatorY, y)

static int16_t ECOCALLMETHOD GetConfiguration(IEcoLab2* me, EcoLab2Config* config) {
    if (me == 0 || config == 0) return ERR_ECO_POINTER;
    *config = FROM(me, lab2)->config;
    return ERR_ECO_SUCCESS;
}
static int16_t ECOCALLMETHOD MyFunction(IEcoHeapSort* me, char_t* name, char_t** copy) {
    IEcoHeapSort* inner;
    if (me == 0) return ERR_ECO_POINTER;
    inner = FROM(me, heap)->containedLab1;
    return inner->pVTbl->MyFunction(inner, name, copy);
}
static void ECOCALLMETHOD SortArray(IEcoSortAndSearch* me, void* base, size_t count,
                                  size_t size, EcoSortCompare_t compare) {
    IEcoSortAndSearch* inner;
    if (me == 0) return;
    inner = FROM(me, sort)->containedSort;
    inner->pVTbl->Sort(inner, base, count, size, compare);
}
static int32_t ECOCALLMETHOD Addition(IEcoCalculatorX* me, int16_t a, int16_t b) {
    IEcoCalculatorX* inner;
    if (me == 0) return -1;
    inner = FROM(me, x)->containedX;
    return inner->pVTbl->Addition(inner, a, b);
}
static int16_t ECOCALLMETHOD Subtraction(IEcoCalculatorX* me, int16_t a, int16_t b) {
    IEcoCalculatorX* inner;
    if (me == 0) return -1;
    inner = FROM(me, x)->containedX;
    return inner->pVTbl->Subtraction(inner, a, b);
}
static int32_t ECOCALLMETHOD Multiplication(IEcoCalculatorY* me, int16_t a, int16_t b) {
    IEcoCalculatorY* inner;
    if (me == 0) return -1;
    inner = FROM(me, y)->containedY;
    return inner->pVTbl->Multiplication(inner, a, b);
}
static int16_t ECOCALLMETHOD Division(IEcoCalculatorY* me, int16_t a, int16_t b) {
    IEcoCalculatorY* inner;
    if (me == 0) return -1;
    inner = FROM(me, y)->containedY;
    return inner->pVTbl->Division(inner, a, b);
}
static IEcoLab2VTbl labTable = { LabQuery, LabAddRef, LabRelease, GetConfiguration };
static IEcoHeapSortVTbl heapTable = { HeapQuery, HeapAddRef, HeapRelease, MyFunction };
static IEcoSortAndSearchVTbl sortTable = { SortQuery, SortAddRef, SortRelease, SortArray };
static IEcoCalculatorXVTbl xTable = { XQuery, XAddRef, XRelease, Addition, Subtraction };
static IEcoCalculatorYVTbl yTable = { YQuery, YAddRef, YRelease, Multiplication, Division };

int16_t CEcoLab2_Create(IEcoUnknown* system, const EcoLab2Config* config,
                       const UGUID* iid, void** out) {
    IEcoMemoryAllocator1* memory = 0;
    IEcoInterfaceBus1* bus = 0;
    CEcoLab2* object;
    IEcoUnknown* controller;
    int16_t result;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (system == 0 || config == 0 || iid == 0) return ERR_ECO_POINTER;
    if (config->aggregateX > 1 || config->aggregateLab1 > 1) return ERR_ECO_INVALIDARG;
    if (config->aggregateX && !IsEqualUGUID(&config->calculatorX, &CID_EcoCalculatorB))
        return ERR_ECO_NOAGGREGATION;
    result = AcquireServices(system, &memory, &bus);
    if (result != 0) return result;
    object = (CEcoLab2*)memory->pVTbl->Alloc(memory, sizeof(*object));
    if (object == 0) {
        bus->pVTbl->Release(bus);
        memory->pVTbl->Release(memory);
        return ERR_ECO_OUTOFMEMORY;
    }
    object->lab2 = &labTable;
    object->heap = &heapTable;
    object->sort = &sortTable;
    object->x = &xTable;
    object->y = &yTable;
    object->refs = 1;
    object->memory = memory;
    object->config = *config;
    object->aggregatedLab1 = 0;
    object->aggregatedX = 0;
    object->containedLab1 = 0;
    object->containedSort = 0;
    object->containedX = 0;
    object->containedY = 0;
    controller = (IEcoUnknown*)&object->lab2;
    if (config->aggregateLab1)
        result = bus->pVTbl->QueryComponent(bus, &CID_EcoHeapSort, controller,
            &IID_IEcoUnknown, (void**)&object->aggregatedLab1);
    else {
        result = bus->pVTbl->QueryComponent(bus, &CID_EcoHeapSort, 0,
            &IID_IEcoHeapSort, (void**)&object->containedLab1);
        if (result == 0)
            result = object->containedLab1->pVTbl->QueryInterface(object->containedLab1,
                &IID_IEcoSortAndSearch, (void**)&object->containedSort);
    }
    if (result == 0) {
        if (config->aggregateX)
            result = bus->pVTbl->QueryComponent(bus, &config->calculatorX, controller,
                &IID_IEcoUnknown, (void**)&object->aggregatedX);
        else
            result = bus->pVTbl->QueryComponent(bus, &config->calculatorX, 0,
                &IID_IEcoCalculatorX, (void**)&object->containedX);
    }
    if (result == 0)
        result = bus->pVTbl->QueryComponent(bus, &config->calculatorY, 0,
            &IID_IEcoCalculatorY, (void**)&object->containedY);
    bus->pVTbl->Release(bus);
    if (result == 0) result = Query(object, iid, out);
    Release(object);
    return result;
}
