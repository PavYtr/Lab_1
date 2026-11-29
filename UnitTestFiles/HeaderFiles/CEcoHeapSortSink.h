#ifndef __C_ECO_HEAP_SORT_SINK_H__
#define __C_ECO_HEAP_SORT_SINK_H__

#include "IEcoHeapSortEvents.h"
#include "IEcoMemoryAllocator1.h"

#define ECO_HEAP_SORT_TRACE 1
#define ECO_HEAP_SORT_STATS 2
#define ECO_HEAP_SORT_RECORDS 64
#define ECO_HEAP_SORT_SNAPSHOT 64

/* Client-owned copies for automatic checks; no borrowed array pointer is stored. */
typedef struct EcoHeapSortRecord {
    char kind; /* S=start, C=compare, W=swap, H=heap built, F=finish */
    size_t left, right;
    int result;
    size_t count, size, copied;
    unsigned char bytes[ECO_HEAP_SORT_SNAPSHOT];
} EcoHeapSortRecord;

typedef struct EcoHeapSortSinkStats {
    size_t started, compares, swaps, built, finished;
    unsigned phase, errors, recorded;
    EcoHeapSortRecord records[ECO_HEAP_SORT_RECORDS];
} EcoHeapSortSinkStats;

typedef struct CEcoHeapSortSink {
    IEcoHeapSortEventsVTbl* m_pVTblEvents;
    uint32_t m_cRef;
    IEcoMemoryAllocator1* m_pIMem;
    unsigned m_Mode;
    int m_Print;
    int16_t m_HandlerResult; /* UnitTest can emulate a failing observer. */
    /* Numeric identity tokens only. Never dereferenced or converted back.
     * The client retains both source identities until all subscriptions end. */
    size_t m_SourceId[2];
    EcoHeapSortSinkStats m_Stats[2];
    unsigned m_UnknownSources;
} CEcoHeapSortSink;

int16_t ECOCALLMETHOD createCEcoHeapSortSink(IEcoMemoryAllocator1* memory,
    unsigned mode, IEcoHeapSortEvents** out);

#endif
