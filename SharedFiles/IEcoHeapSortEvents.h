/* Outgoing interface: defined by HeapSort, implemented only by client sinks. */
#ifndef __I_ECO_HEAP_SORT_EVENTS_H__
#define __I_ECO_HEAP_SORT_EVENTS_H__

#include "IEcoBase1.h"
#include <stddef.h>

/* IEcoHeapSortEvents IID = {4E154708-8090-4777-A5BB-6E7D642B0A39} */
static const UGUID IID_IEcoHeapSortEvents = {0x01, 0x10, {0x4E, 0x15, 0x47, 0x08,
    0x80, 0x90, 0x47, 0x77, 0xA5, 0xBB, 0x6E, 0x7D, 0x64, 0x2B, 0x0A, 0x39}};

typedef struct IEcoHeapSortEvents* IEcoHeapSortEventsPtr_t;

/* Synchronous, single-threaded notifications for valid Sort calls with count >= 2.
 * source is the canonical (controlling, for aggregates) IEcoUnknown, borrowed
 * for the callback. base is a read-only borrowed array, valid only during that
 * callback: never modify it or retain its pointer. Indices/sizes use size_t.
 * Compare is emitted AFTER exactly one comparator call and carries its result;
 * Swap is emitted AFTER the byte swap. HeapBuilt precedes all root extractions.
 * Handler errors are ignored; other sinks and the sorting algorithm continue.
 * No cancellation. Do not recursively sort the same array, change subscriptions,
 * or release the caller's source references during a callback. Each callback may
 * query interfaces and enumerate connections. No threads or marshaling required.
 * Invalid/no-op Sort calls (count < 2) retain their old no-callback behavior.
 * Allocation failure during notification may drop that notification, never Sort.
 */
typedef struct IEcoHeapSortEventsVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoHeapSortEventsPtr_t me, const UGUID* riid, voidptr_t* ppv);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoHeapSortEventsPtr_t me);
    uint32_t (ECOCALLMETHOD *Release)(IEcoHeapSortEventsPtr_t me);

    int16_t (ECOCALLMETHOD *OnSortStarted)(IEcoHeapSortEventsPtr_t me,
        IEcoUnknown* source, const void* base, size_t count, size_t size);
    int16_t (ECOCALLMETHOD *OnCompare)(IEcoHeapSortEventsPtr_t me,
        IEcoUnknown* source, size_t left, size_t right, int result);
    int16_t (ECOCALLMETHOD *OnSortSwap)(IEcoHeapSortEventsPtr_t me,
        IEcoUnknown* source, const void* base, size_t count, size_t size,
        size_t left, size_t right);
    int16_t (ECOCALLMETHOD *OnHeapBuilt)(IEcoHeapSortEventsPtr_t me,
        IEcoUnknown* source, const void* base, size_t count, size_t size);
    int16_t (ECOCALLMETHOD *OnSortFinished)(IEcoHeapSortEventsPtr_t me,
        IEcoUnknown* source, const void* base, size_t count, size_t size);
} IEcoHeapSortEventsVTbl, *IEcoHeapSortEventsVTblPtr_t;

interface IEcoHeapSortEvents {
    struct IEcoHeapSortEventsVTbl* pVTbl;
} IEcoHeapSortEvents;

#endif
