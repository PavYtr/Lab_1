/* Lab3 checks follow the existing CHECK/EcoMain conventions, without a framework. */
#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoHeapSort.h"
#include "IEcoSortAndSearch.h"
#include "CEcoHeapSortSink.h"
#include "CEcoHeapSortConnectionPoint.h"
#include "CEcoHeapSortEnumConnectionPoints.h"
#include "CEcoHeapSortEnumConnections.h"
#include <stdio.h>
#include <string.h>
#define ECO_HEAP_SORT_ONLY
#include "EcoLab2Probe.h"

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define UNKNOWN(p) ((IEcoUnknown*)(p))
#define QUERY(p, iid, out) (UNKNOWN(p)->pVTbl->QueryInterface(UNKNOWN(p), iid, (void**)(out)))
#define DROP(p) (UNKNOWN(p)->pVTbl->Release(UNKNOWN(p)))
#define RELEASE(p) do { if ((p) != 0) { DROP(p); (p) = 0; } } while (0)
#define CHECK(expression) do { ++checks; if (!(expression)) { \
    printf("FAIL Lab3 line %d: %s\n", __LINE__, #expression); goto Done; } } while (0)

static unsigned checks;
static size_t compareCalls;
static const int* comparedBase;
static EcoHeapSortRecord compared[32];

static int ECOCDECLMETHOD CompareInt(const void* a, const void* b) {
    int result = (*(const int*)a > *(const int*)b) - (*(const int*)a < *(const int*)b);
    if (comparedBase != 0 && compareCalls < COUNT(compared)) {
        compared[compareCalls].left = (const int*)a - comparedBase;
        compared[compareCalls].right = (const int*)b - comparedBase;
        compared[compareCalls].result = result;
    }
    ++compareCalls;
    return result;
}
static int ECOCDECLMETHOD CompareDescending(const void* a, const void* b) {
    int result = -CompareInt(a, b);
    if (comparedBase != 0 && compareCalls <= COUNT(compared))
        compared[compareCalls - 1].result = result;
    return result;
}
static int ECOCDECLMETHOD CompareBytes(const void* a, const void* b) {
    return (*(const unsigned char*)a > *(const unsigned char*)b) -
        (*(const unsigned char*)a < *(const unsigned char*)b);
}

static int GetPoint(IEcoSortAndSearch* sort, IEcoConnectionPoint** out) {
    IEcoConnectionPointContainer* container = 0;
    int ok = 0;
    *out = 0;
    if (QUERY(sort, &IID_IEcoConnectionPointContainer, &container) != 0) return 0;
    ok = container->pVTbl->FindConnectionPoint(container, &IID_IEcoHeapSortEvents, out) == 0;
    DROP(container);
    return ok;
}

/* Complete directed QI matrix, repeated before/after subscriptions. */
static int Matrix(void* root, const UGUID** ids, unsigned count) {
    IEcoUnknown* interfaces[4] = {0,0,0,0};
    IEcoUnknown* identity = 0;
    IEcoUnknown* next = 0;
    void* bad;
    unsigned i, j;
    uint32_t refs;
    int ok = 0;
    CHECK(count <= COUNT(interfaces));
    CHECK(QUERY(root, &IID_IEcoUnknown, &identity) == 0);
    for (i = 0; i < count; ++i) CHECK(QUERY(root, ids[i], &interfaces[i]) == 0);
    for (i = 0; i < count; ++i) {
        for (j = 0; j < count; ++j) {
            CHECK(QUERY(interfaces[i], ids[j], &next) == 0 && next == interfaces[j]);
            RELEASE(next);
        }
        CHECK(QUERY(interfaces[i], &IID_IEcoUnknown, &next) == 0 && next == identity);
        RELEASE(next);
        bad = root;
        CHECK(QUERY(interfaces[i], &GID_IEcoSystem, &bad) == ERR_ECO_NOINTERFACE && bad == 0);
        bad = root;
        CHECK(QUERY(interfaces[i], 0, &bad) == ERR_ECO_POINTER && bad == 0);
        CHECK(QUERY(interfaces[i], &IID_IEcoUnknown, 0) == ERR_ECO_POINTER);
        refs = UNKNOWN(root)->pVTbl->AddRef(UNKNOWN(root));
        CHECK(interfaces[i]->pVTbl->AddRef(interfaces[i]) == refs + 1);
        CHECK(DROP(interfaces[i]) == refs);
        CHECK(DROP(root) == refs - 1);
    }
    ok = 1;
Done:
    RELEASE(next); RELEASE(identity);
    for (i = 0; i < count && i < COUNT(interfaces); ++i) RELEASE(interfaces[i]);
    return ok;
}

static const UGUID* sourceIDs[] = {&IID_IEcoUnknown, &IID_IEcoHeapSort,
    &IID_IEcoSortAndSearch, &IID_IEcoConnectionPointContainer};

static int TestPoints(IEcoSortAndSearch* sort, IEcoConnectionPoint* cp) {
    IEcoConnectionPointContainer* container = 0;
    IEcoConnectionPointContainer* parent = 0;
    IEcoEnumConnectionPoints* enumerator = 0;
    IEcoEnumConnectionPoints* clone = 0;
    IEcoConnectionPoint* points[2] = {0,0};
    IEcoConnectionPoint* bad;
    void* outgoing;
    UGUID iid;
    uint32_t fetched = 0;
    int ok = 0;
    const UGUID* cpIDs[] = {&IID_IEcoUnknown, &IID_IEcoConnectionPoint};
    const UGUID* enumIDs[] = {&IID_IEcoUnknown, &IID_IEcoEnumConnectionPoints};
    CHECK(Matrix(sort, sourceIDs, COUNT(sourceIDs)));
    CHECK(Matrix(cp, cpIDs, COUNT(cpIDs)));
    CHECK(QUERY(sort, &IID_IEcoConnectionPointContainer, &container) == 0);
    outgoing = sort;
    CHECK(QUERY(sort, &IID_IEcoHeapSortEvents, &outgoing) == ERR_ECO_NOINTERFACE && outgoing == 0);
    bad = cp;
    CHECK(container->pVTbl->FindConnectionPoint(container, &IID_IEcoSortAndSearch, &bad) != 0 && bad == 0);
    bad = cp;
    CHECK(container->pVTbl->FindConnectionPoint(container, 0, &bad) == ERR_ECO_POINTER && bad == 0);
    CHECK(container->pVTbl->FindConnectionPoint(container, &IID_IEcoHeapSortEvents, 0) == ERR_ECO_POINTER);
    CHECK(cp->pVTbl->GetConnectionInterface(cp, &iid) == 0 && IsEqualUGUID(&iid, &IID_IEcoHeapSortEvents));
    CHECK(cp->pVTbl->GetConnectionInterface(cp, 0) == ERR_ECO_POINTER);
    CHECK(cp->pVTbl->GetConnectionPointContainer(cp, &parent) == 0 && parent == container);
    CHECK(cp->pVTbl->GetConnectionPointContainer(cp, 0) == ERR_ECO_POINTER);
    CHECK(container->pVTbl->EnumConnectionPoints(container, &enumerator) == 0);
    CHECK(Matrix(enumerator, enumIDs, COUNT(enumIDs)));
    CHECK(enumerator->pVTbl->Next(enumerator, 2, points, 0) == ERR_ECO_POINTER);
    CHECK(enumerator->pVTbl->Next(enumerator, 0, points, &fetched) == 0 && fetched == 0);
    CHECK(enumerator->pVTbl->Clone(enumerator, &clone) == 0 && clone != enumerator);
    CHECK(enumerator->pVTbl->Next(enumerator, 2, points, &fetched) == ERR_ECO_FAIL && fetched == 1 && points[0] == cp);
    RELEASE(points[0]);
    CHECK(enumerator->pVTbl->Next(enumerator, 1, points, &fetched) == ERR_ECO_FAIL && fetched == 0);
    CHECK(clone->pVTbl->Next(clone, 1, points, 0) == 0 && points[0] == cp);
    RELEASE(points[0]); RELEASE(clone);
    CHECK(enumerator->pVTbl->Clone(enumerator, &clone) == 0);
    CHECK(enumerator->pVTbl->Reset(enumerator) == 0);
    CHECK(clone->pVTbl->Next(clone, 1, points, &fetched) == ERR_ECO_FAIL && fetched == 0);
    CHECK(enumerator->pVTbl->Skip(enumerator, 0) == 0);
    CHECK(enumerator->pVTbl->Skip(enumerator, 1) == 0);
    CHECK(enumerator->pVTbl->Skip(enumerator, (uint32_t)-1) == ERR_ECO_FAIL);
    CHECK(enumerator->pVTbl->Reset(enumerator) == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 1, points, &fetched) == 0 && fetched == 1 && points[0] == cp);
    ok = 1;
Done:
    RELEASE(points[0]); RELEASE(points[1]); RELEASE(clone); RELEASE(enumerator);
    RELEASE(parent); RELEASE(container);
    return ok;
}

static void DropData(EcoConnectionData* data, uint32_t* count) {
    uint32_t i;
    for (i = 0; i < *count; ++i) { RELEASE(data[i].pUnk); }
    *count = 0;
}
static int TestConnections(IEcoConnectionPoint* cp, uint32_t first, uint32_t second) {
    IEcoEnumConnections* enumerator = 0;
    IEcoEnumConnections* clone = 0;
    EcoConnectionData data[3];
    uint32_t fetched = 0;
    int ok = 0;
    const UGUID* ids[] = {&IID_IEcoUnknown, &IID_IEcoEnumConnections};
    CHECK(cp->pVTbl->EnumConnections(cp, &enumerator) == 0);
    CHECK(Matrix(enumerator, ids, COUNT(ids)));
    CHECK(enumerator->pVTbl->Next(enumerator, 2, data, 0) == ERR_ECO_POINTER);
    CHECK(enumerator->pVTbl->Next(enumerator, 0, data, &fetched) == 0 && fetched == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 1, data, &fetched) == 0 && fetched == 1 && data[0].cCookie == first);
    DropData(data, &fetched);
    CHECK(enumerator->pVTbl->Clone(enumerator, &clone) == 0 && clone != enumerator);
    CHECK(enumerator->pVTbl->Skip(enumerator, 1) == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 1, data, &fetched) == ERR_ECO_FAIL && fetched == 0);
    CHECK(clone->pVTbl->Next(clone, 1, data, &fetched) == 0 && fetched == 1 && data[0].cCookie == second);
    DropData(data, &fetched);
    CHECK(enumerator->pVTbl->Reset(enumerator) == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 2, data, &fetched) == 0 && fetched == 2);
    CHECK(data[0].cCookie == first && data[1].cCookie == second);
    DropData(data, &fetched);
    CHECK(enumerator->pVTbl->Reset(enumerator) == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 3, data, &fetched) == ERR_ECO_FAIL && fetched == 2);
    DropData(data, &fetched);
    CHECK(enumerator->pVTbl->Reset(enumerator) == 0);
    CHECK(enumerator->pVTbl->Skip(enumerator, (uint32_t)-1) == ERR_ECO_FAIL);
    CHECK(enumerator->pVTbl->Skip(enumerator, 0) == 0);
    CHECK(enumerator->pVTbl->Next(enumerator, 1, data, &fetched) == ERR_ECO_FAIL && fetched == 0);
    ok = 1;
Done:
    DropData(data, &fetched); RELEASE(clone); RELEASE(enumerator);
    return ok;
}

static int CheckTrace(EcoHeapSortSinkStats* stats, const int* original, int descending) {
    int work[4];
    unsigned i, comparisons = 0, swaps = 0, heap = 0;
    int temp;
    int ok = 0;
    EcoHeapSortRecord* r;
    CHECK(stats->started == 1 && stats->built == 1 && stats->finished == 1 && stats->errors == 0);
    CHECK(stats->compares == compareCalls && stats->compares == (descending ? 7 : 6));
    CHECK(stats->swaps == 6);
    CHECK(stats->records[0].kind == 'S' && stats->records[stats->recorded - 1].kind == 'F');
    if (!descending) {
        const char expected[] = "SCWCCHWCCWWCWWF";
        CHECK(stats->recorded == sizeof(expected) - 1);
        for (i = 0; i < sizeof(expected) - 1; ++i) CHECK(stats->records[i].kind == expected[i]);
    }
    memcpy(work, original, sizeof(work));
    for (i = 0; i < stats->recorded; ++i) {
        r = &stats->records[i];
        if (r->kind == 'C') {
            CHECK(comparisons < compareCalls && r->left == compared[comparisons].left &&
                r->right == compared[comparisons].right && r->result == compared[comparisons].result);
            ++comparisons;
        }
        if (r->kind == 'W') {
            CHECK(r->left < 4 && r->right < 4);
            temp = work[r->left]; work[r->left] = work[r->right]; work[r->right] = temp;
            ++swaps;
        }
        if (r->kind != 'C') {
            CHECK(r->count == 4 && r->size == sizeof(int) && r->copied == sizeof(work));
            CHECK(memcmp(work, r->bytes, sizeof(work)) == 0);
        }
        if (r->kind == 'H') {
            CHECK(!heap);
            CHECK(descending ? work[0] <= work[1] && work[0] <= work[2] && work[1] <= work[3] :
                work[0] >= work[1] && work[0] >= work[2] && work[1] >= work[3]);
            heap = 1;
        }
    }
    CHECK(comparisons == stats->compares && swaps == stats->swaps && heap);
    ok = 1;
Done:
    return ok;
}

static int TestManyToMany(IEcoInterfaceBus1* bus, IEcoMemoryAllocator1* memory) {
    IEcoSortAndSearch* sort[2] = {0,0};
    IEcoUnknown* identities[2] = {0,0};
    IEcoHeapSortEvents* events[2] = {0,0};
    CEcoHeapSortSink* sinks[2] = {0,0};
    IEcoUnknown* sinkUnknown = 0;
    IEcoConnectionPoint* points[2] = {0,0};
    /* A cookie is meaningful only together with its corresponding point. */
    struct { IEcoConnectionPoint* point; uint32_t cookie; } links[2][2];
    int original[] = {4,1,3,2};
    int values[4];
    int ascending[] = {1,2,3,4}, descending[] = {4,3,2,1};
    unsigned i, j;
    uint32_t badCookie = 123;
    size_t before;
    int ok = 0;
    const UGUID* sinkIDs[] = {&IID_IEcoUnknown, &IID_IEcoHeapSortEvents};
    memset(links, 0, sizeof(links));
    for (i = 0; i < 2; ++i) {
        CHECK(bus->pVTbl->QueryComponent(bus, &CID_EcoHeapSort, 0,
            &IID_IEcoSortAndSearch, (void**)&sort[i]) == 0);
        CHECK(QUERY(sort[i], &IID_IEcoUnknown, &identities[i]) == 0);
        CHECK(GetPoint(sort[i], &points[i]));
    }
    CHECK(identities[0] != identities[1] && points[0] != points[1]);
    memcpy(values, original, sizeof(values));
    sort[0]->pVTbl->Sort(sort[0], values, 4, sizeof(int), CompareInt);
    CHECK(memcmp(values, ascending, sizeof(values)) == 0);
    CHECK(TestPoints(sort[0], points[0]));
    CHECK(points[0]->pVTbl->Advise(points[0], identities[1], &badCookie) == ERR_ECO_NOINTERFACE && badCookie == 0);
    badCookie = 123;
    CHECK(points[0]->pVTbl->Advise(points[0], 0, &badCookie) == ERR_ECO_POINTER && badCookie == 0);
    CHECK(points[0]->pVTbl->Advise(points[0], identities[1], 0) == ERR_ECO_POINTER);
    printf("M:N: two independent HeapSort objects, Trace and Stats each subscribe to A and B\n");
    for (i = 0; i < 2; ++i) {
        CHECK(createCEcoHeapSortSink(memory, i == 0 ? ECO_HEAP_SORT_TRACE : ECO_HEAP_SORT_STATS, &events[i]) == 0);
        sinks[i] = (CEcoHeapSortSink*)events[i];
        sinks[i]->m_Print = 1;
        CHECK(Matrix(events[i], sinkIDs, COUNT(sinkIDs)));
        CHECK(QUERY(events[i], &IID_IEcoUnknown, &sinkUnknown) == 0);
        for (j = 0; j < 2; ++j) {
            sinks[i]->m_SourceId[j] = (size_t)identities[j];
            links[i][j].point = points[j]; /* nested lifetime in points[] */
            CHECK(points[j]->pVTbl->Advise(points[j], sinkUnknown, &links[i][j].cookie) == 0);
            CHECK(links[i][j].cookie != 0);
        }
        RELEASE(sinkUnknown);
        CHECK(sinks[i]->m_cRef == 3);
    }
    CHECK(events[0] != events[1]);
    for (j = 0; j < 2; ++j) {
        CHECK(links[0][j].cookie != links[1][j].cookie);
        CHECK(TestConnections(points[j], links[0][j].cookie, links[1][j].cookie));
        CHECK(Matrix(sort[j], sourceIDs, COUNT(sourceIDs)));
        memcpy(values, original, sizeof(values));
        compareCalls = 0; comparedBase = values;
        sort[j]->pVTbl->Sort(sort[j], values, 4, sizeof(int), j == 0 ? CompareInt : CompareDescending);
        comparedBase = 0;
        CHECK(memcmp(values, j == 0 ? ascending : descending, sizeof(values)) == 0);
        for (i = 0; i < 2; ++i) CHECK(CheckTrace(&sinks[i]->m_Stats[j], original, j != 0));
        printf("Component %c result: %d %d %d %d\n", 'A' + j, values[0], values[1], values[2], values[3]);
    }
    printf("Unadvise Stats from A only; repeat both sorts\n");
    CHECK(links[1][0].point->pVTbl->Unadvise(links[1][0].point, links[1][0].cookie) == 0);
    CHECK(points[0]->pVTbl->Unadvise(points[0], links[1][0].cookie) == ERR_ECO_VALUE_NOT_FOUND);
    links[1][0].cookie = 0;
    CHECK(points[0]->pVTbl->Unadvise(points[0], 0) == ERR_ECO_VALUE_NOT_FOUND);
    CHECK(sinks[1]->m_cRef == 2);
    for (j = 0; j < 2; ++j) {
        memcpy(values, original, sizeof(values));
        sort[j]->pVTbl->Sort(sort[j], values, 4, sizeof(int), j == 0 ? CompareInt : CompareDescending);
        CHECK(memcmp(values, j == 0 ? ascending : descending, sizeof(values)) == 0);
    }
    CHECK(sinks[0]->m_Stats[0].started == 2 && sinks[0]->m_Stats[1].started == 2);
    CHECK(sinks[1]->m_Stats[0].started == 1 && sinks[1]->m_Stats[1].started == 2);
    /* A failing observer is first in B's list: Stats must still receive everything. */
    sinks[0]->m_HandlerResult = ERR_ECO_FAIL;
    sinks[0]->m_Print = sinks[1]->m_Print = 0;
    memcpy(values, original, sizeof(values));
    sort[1]->pVTbl->Sort(sort[1], values, 4, sizeof(int), CompareDescending);
    CHECK(memcmp(values, descending, sizeof(values)) == 0);
    CHECK(sinks[0]->m_Stats[1].finished == 3 && sinks[1]->m_Stats[1].finished == 3);
    CHECK(sinks[0]->m_Stats[1].compares == sinks[1]->m_Stats[1].compares);
    CHECK(sinks[0]->m_Stats[1].swaps == sinks[1]->m_Stats[1].swaps);
    before = sinks[0]->m_Stats[0].started;
    sort[0]->pVTbl->Sort(sort[0], 0, 0, 0, 0);
    sort[0]->pVTbl->Sort(sort[0], 0, 1, 0, 0);
    sort[0]->pVTbl->Sort(sort[0], 0, 4, sizeof(int), CompareInt);
    sort[0]->pVTbl->Sort(sort[0], values, 4, sizeof(int), 0);
    sort[0]->pVTbl->Sort(sort[0], values, 4, 0, CompareInt);
    sort[0]->pVTbl->Sort(sort[0], values, (size_t)-1, 2, CompareInt);
    CHECK(sinks[0]->m_Stats[0].started == before);
    {
        unsigned char bytes[][3] = {{3,9,8},{1,7,6},{2,5,4}};
        const unsigned char expected[][3] = {{1,7,6},{2,5,4},{3,9,8}};
        sort[0]->pVTbl->Sort(sort[0], bytes, 3, 3, CompareBytes);
        CHECK(memcmp(bytes, expected, sizeof(bytes)) == 0);
    }
    for (i = 0; i < 2; ++i) {
        CHECK(sinks[i]->m_UnknownSources == 0);
        for (j = 0; j < 2; ++j) {
            CHECK(sinks[i]->m_Stats[j].errors == 0);
            if (links[i][j].cookie != 0) {
                CHECK(links[i][j].point->pVTbl->Unadvise(links[i][j].point, links[i][j].cookie) == 0);
                links[i][j].cookie = 0;
            }
        }
        CHECK(sinks[i]->m_cRef == 1);
        CHECK(DROP(events[i]) == 0); events[i] = 0;
    }
    CHECK(Matrix(sort[0], sourceIDs, COUNT(sourceIDs)));
    ok = 1;
Done:
    comparedBase = 0;
    RELEASE(sinkUnknown);
    for (i = 0; i < 2; ++i) {
        for (j = 0; j < 2; ++j) {
            if (links[i][j].cookie != 0)
                links[i][j].point->pVTbl->Unadvise(links[i][j].point, links[i][j].cookie);
        }
        RELEASE(events[i]);
    }
    for (j = 0; j < 2; ++j) { RELEASE(points[j]); RELEASE(identities[j]); RELEASE(sort[j]); }
    return ok;
}

/* A minimal controlling unknown exercises the existing aggregation contract.
 * It is a test client, not a replacement component or component factory. */
typedef struct TestOuter {
    IEcoUnknown unknown;
    uint32_t refs;
    IEcoUnknown* inner;
    unsigned destroyed;
} TestOuter;
static uint32_t ECOCALLMETHOD OuterAdd(IEcoUnknown* me) {
    return ++((TestOuter*)me)->refs;
}
static uint32_t ECOCALLMETHOD OuterRelease(IEcoUnknown* me) {
    TestOuter* outer = (TestOuter*)me;
    if (--outer->refs == 0) {
        RELEASE(outer->inner);
        outer->destroyed = 1;
    }
    return outer->refs;
}
static int16_t ECOCALLMETHOD OuterQuery(IEcoUnknown* me, const UGUID* iid, void** out) {
    TestOuter* outer = (TestOuter*)me;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = me; OuterAdd(me); return 0;
    }
    return QUERY(outer->inner, iid, out);
}
static IEcoUnknownVTbl outerTable = {OuterQuery, OuterAdd, OuterRelease};

static int TestAggregation(IEcoMemoryAllocator1* memory) {
    Probe p;
    TestOuter outer;
    IEcoSortAndSearch* sort = 0;
    IEcoConnectionPoint* point = 0;
    IEcoConnectionPointContainer* parent = 0;
    IEcoHeapSortEvents* sink = 0;
    IEcoUnknown* unknown = 0;
    int values[] = {2,1};
    uint32_t cookie = 0;
    int ok = 0;
    ProbeInit(&p, memory);
    outer.unknown.pVTbl = &outerTable; outer.refs = 1; outer.inner = 0; outer.destroyed = 0;
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, &outer.unknown,
        &IID_IEcoUnknown, (void**)&outer.inner) == 0);
    CHECK(outer.refs == 1);
    CHECK(QUERY(&outer.unknown, &IID_IEcoSortAndSearch, &sort) == 0 && outer.refs == 2);
    CHECK(Matrix(sort, sourceIDs, COUNT(sourceIDs)));
    CHECK(GetPoint(sort, &point));
    CHECK(point->pVTbl->GetConnectionPointContainer(point, &parent) == 0);
    CHECK(QUERY(parent, &IID_IEcoUnknown, &unknown) == 0 && unknown == &outer.unknown);
    RELEASE(unknown); RELEASE(parent);
    CHECK(createCEcoHeapSortSink(&p.memory, ECO_HEAP_SORT_STATS, &sink) == 0);
    ((CEcoHeapSortSink*)sink)->m_SourceId[0] = (size_t)&outer.unknown;
    CHECK(QUERY(sink, &IID_IEcoUnknown, &unknown) == 0);
    CHECK(point->pVTbl->Advise(point, unknown, &cookie) == 0);
    RELEASE(unknown);
    sort->pVTbl->Sort(sort, values, 2, sizeof(int), CompareInt);
    CHECK(values[0] == 1 && values[1] == 2);
    CHECK(((CEcoHeapSortSink*)sink)->m_UnknownSources == 0 &&
        ((CEcoHeapSortSink*)sink)->m_Stats[0].finished == 1);
    RELEASE(sort);
    CHECK(OuterRelease(&outer.unknown) == 1 && outer.destroyed == 0);
    CHECK(point->pVTbl->GetConnectionPointContainer(point, &parent) == 0);
    RELEASE(parent);
    CHECK(DROP(point) == 0 && outer.destroyed == 1); point = 0; cookie = 0;
    CHECK(((CEcoHeapSortSink*)sink)->m_cRef == 1);
    RELEASE(sink);
    CHECK(ProbeClean(&p));
    ok = 1;
Done:
    RELEASE(unknown); RELEASE(parent); RELEASE(point); RELEASE(sort); RELEASE(sink);
    if (!outer.destroyed && outer.refs != 0) OuterRelease(&outer.unknown);
    return ok;
}

static int TestLifetime(IEcoMemoryAllocator1* memory) {
    Probe p;
    IEcoSortAndSearch* sort = 0;
    IEcoConnectionPoint* point = 0;
    IEcoConnectionPointContainer* parent = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoEnumConnections* connections = 0;
    IEcoHeapSortEvents* sink = 0;
    IEcoUnknown* sinkUnknown = 0;
    EcoConnectionData data;
    uint32_t cookie = 0, fetched = 0;
    int ok = 0;
    ProbeInit(&p, memory);
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, 0, &IID_IEcoSortAndSearch, (void**)&sort) == 0);
    CHECK(GetPoint(sort, &point));
    CHECK(DROP(sort) == 1); sort = 0;
    /* The CP alone keeps the component alive, including GetCPC and QI back. */
    CHECK(point->pVTbl->GetConnectionPointContainer(point, &parent) == 0);
    CHECK(QUERY(parent, &IID_IEcoSortAndSearch, &sort) == 0);
    RELEASE(sort);
    CHECK(parent->pVTbl->EnumConnectionPoints(parent, &points) == 0);
    RELEASE(parent); RELEASE(point);
    CHECK(points->pVTbl->Next(points, 1, &point, &fetched) == 0 && fetched == 1);
    RELEASE(points);
    CHECK(createCEcoHeapSortSink(&p.memory, ECO_HEAP_SORT_STATS, &sink) == 0);
    CHECK(QUERY(sink, &IID_IEcoUnknown, &sinkUnknown) == 0);
    CHECK(point->pVTbl->Advise(point, sinkUnknown, &cookie) == 0);
    RELEASE(sinkUnknown);
    CHECK(((CEcoHeapSortSink*)sink)->m_cRef == 2);
    CHECK(point->pVTbl->EnumConnections(point, &connections) == 0);
    CHECK(((CEcoHeapSortSink*)sink)->m_cRef == 3);
    CHECK(point->pVTbl->Unadvise(point, cookie) == 0); cookie = 0;
    RELEASE(point); /* component dies, snapshot still holds the sink */
    CHECK(((CEcoHeapSortSink*)sink)->m_cRef == 2);
    RELEASE(sink);
    CHECK(connections->pVTbl->Next(connections, 1, &data, &fetched) == 0 && fetched == 1);
    CHECK(QUERY(data.pUnk, &IID_IEcoHeapSortEvents, &sink) == 0);
    DROP(data.pUnk); fetched = 0;
    RELEASE(connections);
    CHECK(DROP(sink) == 0); sink = 0;
    CHECK(ProbeClean(&p));
    /* Destruction without Unadvise releases every connection as well. */
    ProbeInit(&p, memory);
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, 0, &IID_IEcoSortAndSearch, (void**)&sort) == 0);
    CHECK(GetPoint(sort, &point));
    CHECK(createCEcoHeapSortSink(&p.memory, ECO_HEAP_SORT_STATS, &sink) == 0);
    CHECK(QUERY(sink, &IID_IEcoUnknown, &sinkUnknown) == 0);
    CHECK(point->pVTbl->Advise(point, sinkUnknown, &cookie) == 0);
    RELEASE(sinkUnknown); RELEASE(sink); RELEASE(sort); RELEASE(point); cookie = 0;
    CHECK(ProbeClean(&p));
    ok = 1;
Done:
    RELEASE(sinkUnknown);
    if (point != 0 && cookie != 0) point->pVTbl->Unadvise(point, cookie);
    RELEASE(connections); RELEASE(points); RELEASE(parent); RELEASE(point); RELEASE(sort); RELEASE(sink);
    return ok;
}

/* Deterministic allocation and dependency failures in the new code. */
static uint32_t ECOCALLMETHOD FailListAdd(IEcoList1* me, void* item) {
    (void)me; (void)item;
    return (uint32_t)-1;
}
static int TestFailures(IEcoMemoryAllocator1* memory) {
    Probe p;
    IEcoSortAndSearch* sort = 0;
    IEcoConnectionPoint* point = 0;
    IEcoConnectionPointContainer* parent = 0;
    IEcoEnumConnectionPoints* points = 0;
    IEcoEnumConnectionPoints* pointClone = 0;
    IEcoEnumConnections* connections = 0;
    IEcoEnumConnections* clone = 0;
    IEcoHeapSortEvents* sink = 0;
    IEcoUnknown* unknown = 0;
    IEcoList1* list = 0;
    IEcoList1VTbl listTable;
    IEcoList1VTbl* savedTable = 0;
    unsigned i, type, allocations, queries, baseline;
    uint32_t cookie = 0, otherCookie = 0;
    int16_t result;
    int values[] = {2,1};
    int ok = 0;
    ProbeInit(&p, memory);
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, 0, &IID_IEcoSortAndSearch, (void**)&sort) == 0);
    allocations = p.allocations; queries = p.queries;
    RELEASE(sort);
    CHECK(ProbeClean(&p));
    for (type = 0; type < 2; ++type) {
        for (i = 1; i <= (type == 0 ? allocations : queries); ++i) {
            ProbeInit(&p, memory);
            if (type == 0) p.failAllocation = i; else p.failQuery = i;
            CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, 0,
                &IID_IEcoSortAndSearch, (void**)&sort) != 0 && sort == 0);
            CHECK(ProbeClean(&p));
        }
    }
    ProbeInit(&p, memory);
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoHeapSort, 0, &IID_IEcoSortAndSearch, (void**)&sort) == 0);
    CHECK(GetPoint(sort, &point));
    CHECK(point->pVTbl->GetConnectionPointContainer(point, &parent) == 0);
    baseline = p.live;
    for (i = 1; i <= 2; ++i) {
        p.failAllocation = p.allocations + i;
        CHECK(parent->pVTbl->EnumConnectionPoints(parent, &points) == ERR_ECO_OUTOFMEMORY && points == 0);
        CHECK(p.live == baseline);
    }
    p.failAllocation = 0;
    CHECK(parent->pVTbl->EnumConnectionPoints(parent, &points) == 0);
    baseline = p.live;
    for (i = 1; i <= 2; ++i) {
        p.failAllocation = p.allocations + i;
        CHECK(points->pVTbl->Clone(points, &pointClone) == ERR_ECO_OUTOFMEMORY && pointClone == 0);
        CHECK(p.live == baseline);
    }
    RELEASE(points);
    p.failAllocation = p.allocations + 1;
    CHECK(createCEcoHeapSortSink(&p.memory, ECO_HEAP_SORT_STATS, &sink) == ERR_ECO_OUTOFMEMORY && sink == 0);
    p.failAllocation = 0;
    CHECK(createCEcoHeapSortSink(&p.memory, ECO_HEAP_SORT_STATS, &sink) == 0);
    CHECK(QUERY(sort, &IID_IEcoUnknown, &unknown) == 0);
    ((CEcoHeapSortSink*)sink)->m_SourceId[0] = (size_t)unknown;
    RELEASE(unknown);
    CHECK(QUERY(sink, &IID_IEcoUnknown, &unknown) == 0);
    p.failAllocation = p.allocations + 1;
    CHECK(point->pVTbl->Advise(point, unknown, &cookie) == ERR_ECO_OUTOFMEMORY && cookie == 0);
    CHECK(((CEcoHeapSortSink*)sink)->m_cRef == 2);
    p.failAllocation = 0;
    /* Inject a List.Add failure at its public boundary, not inside vendor code. */
    list = ((CEcoHeapSortConnectionPoint*)point)->m_pSinkList;
    savedTable = list->pVTbl; listTable = *savedTable;
    listTable.Add = FailListAdd; list->pVTbl = &listTable;
    result = point->pVTbl->Advise(point, unknown, &cookie);
    list->pVTbl = savedTable; savedTable = 0;
    CHECK(result == ERR_ECO_OUTOFMEMORY && cookie == 0 &&
        ((CEcoHeapSortSink*)sink)->m_cRef == 2);
    CHECK(point->pVTbl->Advise(point, unknown, &cookie) == 0);
    /* Force wrap and collision: active cookie 1 must not be reused. */
    ((CEcoHeapSortConnectionPoint*)point)->m_cNextCookie = (uint32_t)-1;
    CHECK(point->pVTbl->Advise(point, unknown, &otherCookie) == 0 && otherCookie != 0 && otherCookie != cookie);
    CHECK(point->pVTbl->Unadvise(point, cookie) == 0); cookie = 0;
    CHECK(point->pVTbl->Advise(point, unknown, &cookie) == 0 && cookie != otherCookie);
    CHECK(point->pVTbl->Unadvise(point, otherCookie) == 0); otherCookie = 0;
    baseline = p.live;
    for (i = 1; i <= 2; ++i) {
        p.failAllocation = p.allocations + i;
        CHECK(point->pVTbl->EnumConnections(point, &connections) == ERR_ECO_OUTOFMEMORY && connections == 0);
        CHECK(p.live == baseline && ((CEcoHeapSortSink*)sink)->m_cRef == 3);
    }
    p.failAllocation = 0;
    CHECK(point->pVTbl->EnumConnections(point, &connections) == 0);
    baseline = p.live;
    for (i = 1; i <= 2; ++i) {
        p.failAllocation = p.allocations + i;
        CHECK(connections->pVTbl->Clone(connections, &clone) == ERR_ECO_OUTOFMEMORY && clone == 0);
        CHECK(p.live == baseline);
    }
    RELEASE(connections);
    /* Cannot allocate the first notification's enumerator; Sort still succeeds. */
    p.failAllocation = p.allocations + 1;
    sort->pVTbl->Sort(sort, values, 2, sizeof(int), CompareInt);
    CHECK(values[0] == 1 && values[1] == 2);
    p.failAllocation = 0;
    CHECK(point->pVTbl->Unadvise(point, cookie) == 0); cookie = 0;
    CHECK(point->pVTbl->EnumConnections(point, &connections) == 0);
    {
        EcoConnectionData data;
        uint32_t fetched = 123;
        CHECK(connections->pVTbl->Next(connections, 1, &data, &fetched) == ERR_ECO_FAIL && fetched == 0);
    }
    RELEASE(connections); RELEASE(unknown); RELEASE(sink);
    RELEASE(parent); RELEASE(point); RELEASE(sort);
    CHECK(ProbeClean(&p));
    result = createCEcoHeapSortEnumConnections(&p.memory, 0, 0, 1, &connections);
    CHECK(result == ERR_ECO_POINTER && connections == 0);
    ok = 1;
Done:
    p.failAllocation = 0;
    if (savedTable != 0) list->pVTbl = savedTable;
    if (point != 0 && cookie != 0) point->pVTbl->Unadvise(point, cookie);
    if (point != 0 && otherCookie != 0) point->pVTbl->Unadvise(point, otherCookie);
    RELEASE(clone); RELEASE(connections); RELEASE(pointClone); RELEASE(points); RELEASE(parent);
    RELEASE(point); RELEASE(sort); RELEASE(unknown); RELEASE(sink);
    return ok;
}

int16_t EcoMain(IEcoUnknown* system) {
    IEcoSystem1* sys = 0;
    IEcoInterfaceBus1* bus = 0;
    IEcoMemoryAllocator1* memory = 0;
    int ok = 0, listRegistered = 0, heapRegistered = 0;
    if (system == 0) return ERR_ECO_POINTER;
    CHECK(QUERY(system, &GID_IEcoSystem, &sys) == 0);
    CHECK(QUERY(sys, &IID_IEcoInterfaceBus1, &bus) == 0);
    CHECK(bus->pVTbl->QueryComponent(bus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&memory) == 0);
    CHECK(bus->pVTbl->RegisterComponent(bus, &CID_EcoList1,
        UNKNOWN(GetIEcoComponentFactoryPtr_53884AFC93C448ECAA929C8D3A562281)) == 0);
    listRegistered = 1;
    CHECK(bus->pVTbl->RegisterComponent(bus, &CID_EcoHeapSort,
        UNKNOWN(GetIEcoComponentFactoryPtr_A3A5BD4760D34C1691719DF4D8D41318)) == 0);
    heapRegistered = 1;
    CHECK(TestManyToMany(bus, memory));
    CHECK(TestAggregation(memory));
    CHECK(TestLifetime(memory));
    CHECK(TestFailures(memory));
    printf("PASS Lab3: %u checks; M:N, five events, QI, enumerators, lifetime and failure cleanup\n", checks);
    ok = 1;
Done:
    if (heapRegistered) bus->pVTbl->UnRegisterComponent(bus, &CID_EcoHeapSort);
    if (listRegistered) bus->pVTbl->UnRegisterComponent(bus, &CID_EcoList1);
    RELEASE(memory); RELEASE(bus); RELEASE(sys);
    return ok ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
}
