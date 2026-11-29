#include "CEcoHeapSortSink.h"
#include <stdio.h>

static int16_t ECOCALLMETHOD Query(IEcoHeapSortEvents* me, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (me == 0 || iid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(iid, &IID_IEcoUnknown) && !IsEqualUGUID(iid, &IID_IEcoHeapSortEvents))
        return ERR_ECO_NOINTERFACE;
    *out = me;
    me->pVTbl->AddRef(me);
    return ERR_ECO_SUCCESS;
}
static uint32_t ECOCALLMETHOD AddRef(IEcoHeapSortEvents* me) {
    return me == 0 ? (uint32_t)-1 : ++((CEcoHeapSortSink*)me)->m_cRef;
}
static uint32_t ECOCALLMETHOD Release(IEcoHeapSortEvents* me) {
    CEcoHeapSortSink* object = (CEcoHeapSortSink*)me;
    IEcoMemoryAllocator1* memory;
    if (me == 0) return (uint32_t)-1;
    if (--object->m_cRef != 0) return object->m_cRef;
    memory = object->m_pIMem;
    memory->pVTbl->Free(memory, object);
    memory->pVTbl->Release(memory);
    return 0;
}

static int16_t Record(IEcoHeapSortEvents* me, IEcoUnknown* source, char kind,
    const void* base, size_t count, size_t size, size_t left, size_t right, int result) {
    CEcoHeapSortSink* object = (CEcoHeapSortSink*)me;
    EcoHeapSortSinkStats* stats;
    EcoHeapSortRecord* record;
    unsigned index;
    size_t i, bytes;
    if (me == 0 || source == 0) return ERR_ECO_POINTER;
    for (index = 0; index < 2; ++index) {
        if (object->m_SourceId[index] == (size_t)source) break;
    }
    if (index == 2) { ++object->m_UnknownSources; return ERR_ECO_INVALIDARG; }
    stats = &object->m_Stats[index];
    if (kind == 'S') {
        if (stats->phase != 0) ++stats->errors;
        stats->phase = 1; ++stats->started;
    }
    else if (kind == 'H') {
        if (stats->phase != 1) ++stats->errors;
        stats->phase = 2; ++stats->built;
    }
    else if (kind == 'F') {
        if (stats->phase != 2) ++stats->errors;
        stats->phase = 0; ++stats->finished;
    }
    else {
        if (stats->phase != 1 && stats->phase != 2) ++stats->errors;
        if (kind == 'C') ++stats->compares;
        if (kind == 'W') ++stats->swaps;
    }
    if (stats->recorded < ECO_HEAP_SORT_RECORDS) {
        record = &stats->records[stats->recorded++];
        record->kind = kind;
        record->left = left; record->right = right; record->result = result;
        record->count = count; record->size = size; record->copied = 0;
        if (base != 0 && size != 0 && count <= (size_t)-1 / size) {
            bytes = count * size;
            if (bytes > sizeof(record->bytes)) bytes = sizeof(record->bytes);
            for (i = 0; i < bytes; ++i) record->bytes[i] = ((const unsigned char*)base)[i];
            record->copied = bytes;
        }
    }
    if (object->m_Print && object->m_Mode == ECO_HEAP_SORT_TRACE) {
        if (kind == 'C') printf("Trace %c: compare [%lu,%lu] -> %d\n",
            'A' + index, (unsigned long)left, (unsigned long)right, result);
        else if (kind == 'W') printf("Trace %c: swapped [%lu,%lu]\n",
            'A' + index, (unsigned long)left, (unsigned long)right);
        else printf("Trace %c: %s (%lu elements)\n", 'A' + index,
            kind == 'S' ? "started" : kind == 'H' ? "heap built" : "finished",
            (unsigned long)count);
    }
    if (object->m_Print && object->m_Mode == ECO_HEAP_SORT_STATS && kind == 'F') {
        printf("Stats %c: runs=%lu comparisons=%lu swaps=%lu heaps=%lu finished=%lu\n",
            'A' + index, (unsigned long)stats->started, (unsigned long)stats->compares,
            (unsigned long)stats->swaps, (unsigned long)stats->built, (unsigned long)stats->finished);
    }
    return object->m_HandlerResult;
}
static int16_t ECOCALLMETHOD OnSortStarted(IEcoHeapSortEvents* me, IEcoUnknown* source,
    const void* base, size_t count, size_t size) {
    return Record(me, source, 'S', base, count, size, 0, 0, 0);
}
static int16_t ECOCALLMETHOD OnCompare(IEcoHeapSortEvents* me, IEcoUnknown* source,
    size_t left, size_t right, int result) {
    return Record(me, source, 'C', 0, 0, 0, left, right, result);
}
static int16_t ECOCALLMETHOD OnSortSwap(IEcoHeapSortEvents* me, IEcoUnknown* source,
    const void* base, size_t count, size_t size, size_t left, size_t right) {
    return Record(me, source, 'W', base, count, size, left, right, 0);
}
static int16_t ECOCALLMETHOD OnHeapBuilt(IEcoHeapSortEvents* me, IEcoUnknown* source,
    const void* base, size_t count, size_t size) {
    return Record(me, source, 'H', base, count, size, 0, 0, 0);
}
static int16_t ECOCALLMETHOD OnSortFinished(IEcoHeapSortEvents* me, IEcoUnknown* source,
    const void* base, size_t count, size_t size) {
    return Record(me, source, 'F', base, count, size, 0, 0, 0);
}
static IEcoHeapSortEventsVTbl sinkTable = {
    Query, AddRef, Release, OnSortStarted, OnCompare, OnSortSwap, OnHeapBuilt, OnSortFinished
};

int16_t ECOCALLMETHOD createCEcoHeapSortSink(IEcoMemoryAllocator1* memory,
    unsigned mode, IEcoHeapSortEvents** out) {
    CEcoHeapSortSink* object;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (memory == 0) return ERR_ECO_POINTER;
    if (mode != ECO_HEAP_SORT_TRACE && mode != ECO_HEAP_SORT_STATS) return ERR_ECO_INVALIDARG;
    object = (CEcoHeapSortSink*)memory->pVTbl->Alloc(memory, sizeof(*object));
    if (object == 0) return ERR_ECO_OUTOFMEMORY;
    memory->pVTbl->Fill(memory, object, 0, sizeof(*object));
    object->m_pVTblEvents = &sinkTable;
    object->m_cRef = 1;
    object->m_Mode = mode;
    object->m_pIMem = memory;
    memory->pVTbl->AddRef(memory);
    *out = (IEcoHeapSortEvents*)object;
    return ERR_ECO_SUCCESS;
}
