/* Test-only Eco services: real component factories and the real Eco allocator,
 * with allocation accounting and deterministic failure injection. */
#ifndef ECO_LAB2_PROBE_H
#define ECO_LAB2_PROBE_H
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IdEcoMemoryManager1.h"
#include "IdEcoList1.h"
#include <stddef.h>

typedef struct Probe {
    IEcoSystem1 system;
    IEcoInterfaceBus1 bus;
    IEcoMemoryAllocator1 memory;
    IEcoMemoryAllocator1* actualMemory;
    uint32_t sysRefs, busRefs, memRefs;
    unsigned allocations, queries, live, frees, badFrees;
    unsigned failAllocation, failQuery;
    unsigned inListFactory;
    void* blocks[128];
    unsigned blockCount;
    const UGUID* missing;
    void* data;
} Probe;
#define PROBE(me, field) ((Probe*)((unsigned char*)(me) - offsetof(Probe, field)))

static uint32_t ECOCALLMETHOD SysAdd(IEcoSystem1* me) { return ++PROBE(me, system)->sysRefs; }
static uint32_t ECOCALLMETHOD SysRelease(IEcoSystem1* me) { return --PROBE(me, system)->sysRefs; }
static uint32_t ECOCALLMETHOD BusAdd(IEcoInterfaceBus1* me) { return ++PROBE(me, bus)->busRefs; }
static uint32_t ECOCALLMETHOD BusRelease(IEcoInterfaceBus1* me) { return --PROBE(me, bus)->busRefs; }
static uint32_t ECOCALLMETHOD MemAdd(IEcoMemoryAllocator1* me) { return ++PROBE(me, memory)->memRefs; }
static uint32_t ECOCALLMETHOD MemRelease(IEcoMemoryAllocator1* me) { return --PROBE(me, memory)->memRefs; }
static int16_t ECOCALLMETHOD SysQuery(IEcoSystem1* me, const UGUID* iid, void** out) {
    Probe* p = PROBE(me, system);
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &GID_IEcoSystem) || IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = &p->system; SysAdd(&p->system);
    }
    else if (IsEqualUGUID(iid, &IID_IEcoInterfaceBus1)) {
        *out = &p->bus; BusAdd(&p->bus);
    }
    else return ERR_ECO_NOINTERFACE;
    return ERR_ECO_SUCCESS;
}
static void ECOCALLMETHOD SysSet(IEcoSystem1* me, void* data) { PROBE(me, system)->data = data; }
static void* ECOCALLMETHOD SysGet(IEcoSystem1* me) { return PROBE(me, system)->data; }
static int16_t ECOCALLMETHOD BusQuery(IEcoInterfaceBus1* me, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoInterfaceBus1)) { *out = me; BusAdd(me); return 0; }
    if (IsEqualUGUID(iid, &IID_IEcoUnknown))
        return SysQuery(&PROBE(me, bus)->system, iid, out);
    /* Exercise the standard allocator when MemExt is unavailable. */
    return ERR_ECO_NOINTERFACE;
}
static int16_t ECOCALLMETHOD MemQuery(IEcoMemoryAllocator1* me, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoMemoryAllocator1) || IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = me; MemAdd(me); return 0;
    }
    return ERR_ECO_NOINTERFACE;
}
static void* ECOCALLMETHOD MemAlloc(IEcoMemoryAllocator1* me, uint32_t size) {
    Probe* p = PROBE(me, memory);
    void* block;
    ++p->allocations;
    if (p->allocations == p->failAllocation || p->blockCount == 128) return 0;
    block = p->actualMemory->pVTbl->Alloc(p->actualMemory, size);
    if (block != 0) { p->blocks[p->blockCount++] = block; ++p->live; }
    return block;
}
static void ECOCALLMETHOD MemFree(IEcoMemoryAllocator1* me, void* block) {
    Probe* p = PROBE(me, memory);
    unsigned i;
    if (block == 0) return;
    for (i = 0; i < p->blockCount; ++i) {
        if (p->blocks[i] == block) {
            p->blocks[i] = 0;
            --p->live; ++p->frees;
            p->actualMemory->pVTbl->Free(p->actualMemory, block);
            return;
        }
    }
    ++p->badFrees;
}
static void* ECOCALLMETHOD MemRealloc(IEcoMemoryAllocator1* me, void* old, uint32_t size) {
    Probe* p = PROBE(me, memory);
    uint32_t oldSize;
    void* block;
    if (old == 0) return MemAlloc(me, size);
    oldSize = p->actualMemory->pVTbl->RetrieveSize(p->actualMemory, old);
    block = MemAlloc(me, size);
    if (block != 0) {
        p->actualMemory->pVTbl->Copy(p->actualMemory, block, old, oldSize < size ? oldSize : size);
        MemFree(me, old);
    }
    return block;
}
static void* ECOCALLMETHOD MemCopy(IEcoMemoryAllocator1* me, void* dst, void* src, uint32_t size) {
    IEcoMemoryAllocator1* actual = PROBE(me, memory)->actualMemory;
    return actual->pVTbl->Copy(actual, dst, src, size);
}
static void* ECOCALLMETHOD MemFill(IEcoMemoryAllocator1* me, void* dst, char_t byte, uint32_t size) {
    IEcoMemoryAllocator1* actual = PROBE(me, memory)->actualMemory;
    return actual->pVTbl->Fill(actual, dst, byte, size);
}
static int16_t ECOCALLMETHOD MemCompare(IEcoMemoryAllocator1* me, void* a, void* b, uint32_t size) {
    IEcoMemoryAllocator1* actual = PROBE(me, memory)->actualMemory;
    return actual->pVTbl->Compare(actual, a, b, size);
}
static uint32_t ECOCALLMETHOD MemSize(IEcoMemoryAllocator1* me, void* block) {
    IEcoMemoryAllocator1* actual = PROBE(me, memory)->actualMemory;
    return actual->pVTbl->RetrieveSize(actual, block);
}
static int16_t ECOCALLMETHOD BusInit(IEcoInterfaceBus1* me) { (void)me; return 0; }
static int16_t ECOCALLMETHOD BusInitWith(IEcoInterfaceBus1* me, void* address, uint32_t size) {
    (void)me; (void)address; (void)size; return ERR_ECO_INVALIDARG;
}
static int16_t ECOCALLMETHOD BusRegister(IEcoInterfaceBus1* me, const UGUID* cid, IEcoUnknown* factory) {
    (void)me; (void)cid; (void)factory; return ERR_ECO_INVALIDARG;
}
static int16_t ECOCALLMETHOD BusUnregister(IEcoInterfaceBus1* me, const UGUID* cid) {
    (void)me; (void)cid; return ERR_ECO_INVALIDARG;
}
static int16_t ECOCALLMETHOD BusComponent(IEcoInterfaceBus1* me, const UGUID* cid,
                                         IEcoUnknown* outer, const UGUID* iid, void** out) {
    Probe* p = PROBE(me, bus);
    IEcoComponentFactory* factory = 0;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (cid == 0 || iid == 0) return ERR_ECO_POINTER;
    /* Fault injection covers project code and the List1 acquisition boundary.
     * The prebuilt List1 uses the actual allocator: its internals are not ours
     * (the shipped binary leaks an allocator reference on failed construction). */
    if (p->inListFactory && IsEqualUGUID(cid, &CID_EcoMemoryManager1)) {
        return p->actualMemory->pVTbl->QueryInterface(p->actualMemory, iid, out);
    }
    ++p->queries;
    if (p->queries == p->failQuery || (p->missing != 0 && IsEqualUGUID(cid, p->missing)))
        return ERR_ECO_FAIL;
    if (IsEqualUGUID(cid, &CID_EcoMemoryManager1)) {
        *out = &p->memory; MemAdd(&p->memory); return 0;
    }
    if (IsEqualUGUID(cid, &CID_EcoHeapSort)) factory = GetIEcoComponentFactoryPtr_A3A5BD4760D34C1691719DF4D8D41318;
    else if (IsEqualUGUID(cid, &CID_EcoList1)) {
        int16_t result;
        factory = GetIEcoComponentFactoryPtr_53884AFC93C448ECAA929C8D3A562281;
        p->inListFactory = 1;
        result = factory->pVTbl->Alloc(factory, (IEcoUnknown*)&p->system, outer, iid, out);
        p->inListFactory = 0;
        return result;
    }
#ifndef ECO_HEAP_SORT_ONLY
    else if (IsEqualUGUID(cid, &CID_EcoCalculatorA)) factory = GetIEcoComponentFactoryPtr_4828F6552E4540E78121EBD220DC360E;
    else if (IsEqualUGUID(cid, &CID_EcoCalculatorB)) factory = GetIEcoComponentFactoryPtr_AE202E543CE54550899603BD70C62565;
    else if (IsEqualUGUID(cid, &CID_EcoCalculatorD)) factory = GetIEcoComponentFactoryPtr_3A8E44677E82475CB4A3719ED8397E61;
    else if (IsEqualUGUID(cid, &CID_EcoCalculatorE)) factory = GetIEcoComponentFactoryPtr_872FEF1DE3314B87AD44D1E7C232C2F0;
    else if (IsEqualUGUID(cid, &CID_EcoLab2)) factory = GetIEcoComponentFactoryPtr_7414119208E64736AB0291D080C56228;
#endif
    if (factory == 0) return ERR_ECO_NOINTERFACE;
    return factory->pVTbl->Alloc(factory, (IEcoUnknown*)&p->system, outer, iid, out);
}
static IEcoSystem1VTbl sysTable = { SysQuery, SysAdd, SysRelease, SysSet, SysGet };
static IEcoInterfaceBus1VTbl busTable = {
    BusQuery, BusAdd, BusRelease, BusInit, BusInitWith, BusRegister, BusUnregister, BusComponent
};
static IEcoMemoryAllocator1VTbl memTable = {
    MemQuery, MemAdd, MemRelease, MemAlloc, MemFree, MemRealloc, MemCopy, MemFill, MemCompare, MemSize
};
static void ProbeInit(Probe* p, IEcoMemoryAllocator1* memory) {
    unsigned i;
    unsigned char* bytes = (unsigned char*)p;
    for (i = 0; i < sizeof(*p); ++i) bytes[i] = 0;
    p->system.pVTbl = &sysTable;
    p->bus.pVTbl = &busTable;
    p->memory.pVTbl = &memTable;
    p->actualMemory = memory;
    p->sysRefs = p->busRefs = p->memRefs = 1;
}
static int ProbeClean(Probe* p) {
    return p->live == 0 && p->badFrees == 0 && p->sysRefs == 1 && p->busRefs == 1 && p->memRefs == 1;
}
#endif
