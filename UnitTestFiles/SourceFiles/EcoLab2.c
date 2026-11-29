/* Integration, ACOM identity, reference counts and failure-path tests. */
#include "IEcoSystem1.h"
#include "IdEcoInterfaceBus1.h"
#include "IdEcoHeapSort.h"
#include "IdEcoLab2.h"
#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorC.h"
#include "IdEcoCalculatorD.h"
#include "IdEcoCalculatorE.h"
#include "CEcoHeapSort.h"
#include "CEcoLab2.h"
#include "CEcoCalculator.h"
#include <stdio.h>
#include <limits.h>
#include <stddef.h>
#include "EcoLab2Probe.h"

#define CHECK(expression) do { if (!(expression)) { \
    printf("FAIL line %d: %s\n", __LINE__, #expression); return 0; } } while (0)
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))
#define UNKNOWN(p) ((IEcoUnknown*)(p))
#define QUERY(p, iid, out) (UNKNOWN(p)->pVTbl->QueryInterface(UNKNOWN(p), iid, (void**)(out)))
#define DROP(p) (UNKNOWN(p)->pVTbl->Release(UNKNOWN(p)))

static unsigned matrices, recipes, faultCases;
static const UGUID* publicIDs[] = {
    &IID_IEcoUnknown, &IID_IEcoLab2, &IID_IEcoHeapSort,
    &IID_IEcoSortAndSearch, &IID_IEcoCalculatorX, &IID_IEcoCalculatorY
};
static int ECOCDECLMETHOD CompareInt(const void* a, const void* b) {
    return (*(const int*)a > *(const int*)b) - (*(const int*)a < *(const int*)b);
}
static int CheckArithmetic(IEcoCalculatorX* x, IEcoCalculatorY* y) {
    CHECK(x->pVTbl->Addition(x, 3, 5) == 8);
    CHECK(x->pVTbl->Addition(x, -30000, 30000) == 0);
    CHECK(x->pVTbl->Addition(x, 32767, 32767) == 65534);
    CHECK(x->pVTbl->Addition(x, -32768, -32768) == -65536);
    CHECK(x->pVTbl->Subtraction(x, 3, 5) == -2);
    CHECK(x->pVTbl->Subtraction(x, -100, -12) == -88);
    CHECK(x->pVTbl->Subtraction(x, -32768, 32767) == (int16_t)-65535);
    if (y != 0) {
        CHECK(y->pVTbl->Multiplication(y, -7, 8) == -56);
        CHECK(y->pVTbl->Multiplication(y, -32768, -32768) == 1073741824);
        CHECK(y->pVTbl->Multiplication(y, 32767, 32767) == 1073676289);
        CHECK(y->pVTbl->Division(y, 27, 4) == 6);
        CHECK(y->pVTbl->Division(y, -27, 4) == -6);
        CHECK(y->pVTbl->Division(y, -27, -4) == 6);
        CHECK(y->pVTbl->Division(y, 7, 0) == 0);
        CHECK(y->pVTbl->Division(y, -32768, -1) == (int16_t)32768);
    }
    return 1;
}
static int CheckLegacy(IEcoHeapSort* heap, IEcoSortAndSearch* sort) {
    int values[] = {INT_MAX, -7, 0, 3, -7, INT_MIN};
    int expected[] = {INT_MIN, -7, -7, 0, 3, INT_MAX};
    char_t* copy = 0;
    char_t text[] = "Lab1 inside Lab2";
    unsigned i;
    sort->pVTbl->Sort(sort, values, COUNT(values), sizeof(int), CompareInt);
    for (i = 0; i < COUNT(values); ++i) CHECK(values[i] == expected[i]);
    CHECK(heap->pVTbl->MyFunction(heap, text, &copy) == 0 && copy != 0);
    for (i = 0; i < sizeof(text); ++i) CHECK(copy[i] == text[i]);
    CHECK(heap->pVTbl->MyFunction(heap, copy, &copy) == 0 && copy != 0);
    return 1;
}

static int Matrix(void* root, const UGUID** ids, unsigned count) {
    void* interfaces[6] = {0,0,0,0,0,0};
    void* next = 0;
    void* identity = 0;
    void* bad;
    unsigned i, j;
    uint32_t before;
    CHECK(count <= COUNT(interfaces));
    CHECK(QUERY(root, &IID_IEcoUnknown, &identity) == 0);
    for (i = 0; i < count; ++i) CHECK(QUERY(root, ids[i], &interfaces[i]) == 0);
    for (i = 0; i < count; ++i) {
        for (j = 0; j < count; ++j) {
            CHECK(QUERY(interfaces[i], ids[j], &next) == 0);
            CHECK(next == interfaces[j]);
            DROP(next);
        }
        CHECK(QUERY(interfaces[i], &IID_IEcoUnknown, &next) == 0 && next == identity);
        DROP(next);
        bad = root;
        CHECK(QUERY(interfaces[i], &GID_IEcoSystem, &bad) == ERR_ECO_NOINTERFACE && bad == 0);
        bad = root;
        CHECK(QUERY(interfaces[i], 0, &bad) == ERR_ECO_POINTER && bad == 0);
        CHECK(QUERY(interfaces[i], &IID_IEcoUnknown, 0) == ERR_ECO_POINTER);
        before = UNKNOWN(interfaces[i])->pVTbl->AddRef(UNKNOWN(interfaces[i]));
        CHECK(UNKNOWN(root)->pVTbl->AddRef(UNKNOWN(root)) == before + 1);
        CHECK(DROP(interfaces[i]) == before);
        CHECK(DROP(root) == before - 1);
    }
    for (i = 0; i < count; ++i) DROP(interfaces[i]);
    DROP(identity);
    ++matrices;
    return 1;
}

static int TestCalculator(IEcoInterfaceBus1* bus, const UGUID* cid, int hasY) {
    IEcoCalculatorX* x = 0;
    IEcoCalculatorY* y = 0;
    const UGUID* ids[] = {&IID_IEcoUnknown, &IID_IEcoCalculatorX, &IID_IEcoCalculatorY};
    void* bad = bus;
    CHECK(bus->pVTbl->QueryComponent(bus, cid, 0, &IID_IEcoCalculatorX, (void**)&x) == 0);
    if (hasY) CHECK(QUERY(x, &IID_IEcoCalculatorY, &y) == 0);
    else CHECK(QUERY(x, &IID_IEcoCalculatorY, &bad) == ERR_ECO_NOINTERFACE && bad == 0);
    CHECK(Matrix(x, ids, hasY ? 3 : 2));
    CHECK(CheckArithmetic(x, y));
    if (y != 0) {
        CHECK(DROP(x) == 1);
        CHECK(y->pVTbl->Multiplication(y, 6, 7) == 42);
        CHECK(DROP(y) == 0);
    }
    else CHECK(DROP(x) == 0);
    return 1;
}

/* A stack-resident outer used to check the aggregate protocol independently of
 * Lab2. Its last public Release destroys the real inner component exactly once. */
typedef struct TestOuter {
    IEcoUnknown unknown;
    uint32_t refs;
    IEcoUnknown* inner;
    unsigned destroyed;
} TestOuter;
static uint32_t ECOCALLMETHOD OuterAdd(IEcoUnknown* me) { return ++((TestOuter*)me)->refs; }
static uint32_t ECOCALLMETHOD OuterRelease(IEcoUnknown* me) {
    TestOuter* outer = (TestOuter*)me;
    if (--outer->refs == 0) {
        ++outer->destroyed;
        outer->inner->pVTbl->Release(outer->inner);
        outer->inner = 0;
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
    return outer->inner->pVTbl->QueryInterface(outer->inner, iid, out);
}
static IEcoUnknownVTbl outerTable = {OuterQuery, OuterAdd, OuterRelease};

static int TestAggregate(IEcoComponentFactory* factory, IEcoMemoryAllocator1* memory,
                         const UGUID* publicID, int isLab1) {
    Probe p;
    TestOuter outer;
    IEcoUnknown* publicInterface = 0;
    IEcoUnknown* privateAgain = 0;
    IEcoUnknown* identity = 0;
    void* invalid = factory;
    ProbeInit(&p, memory);
    outer.unknown.pVTbl = &outerTable;
    outer.refs = 1; outer.inner = 0; outer.destroyed = 0;
    CHECK(factory->pVTbl->Alloc(factory, (IEcoUnknown*)&p.system, &outer.unknown,
        publicID, &invalid) == ERR_ECO_NOAGGREGATION && invalid == 0);
    CHECK(p.allocations == 0);
    CHECK(factory->pVTbl->Alloc(factory, (IEcoUnknown*)&p.system, &outer.unknown,
        &IID_IEcoUnknown, (void**)&outer.inner) == 0);
    CHECK(outer.refs == 1); /* construction must not retain the controller */
    CHECK(QUERY(outer.inner, &IID_IEcoUnknown, &privateAgain) == 0);
    CHECK(privateAgain == outer.inner && privateAgain != &outer.unknown && outer.refs == 1);
    CHECK(DROP(privateAgain) == 1);
    CHECK(QUERY(outer.inner, publicID, &publicInterface) == 0 && outer.refs == 2);
    CHECK(QUERY(publicInterface, &IID_IEcoUnknown, &identity) == 0);
    CHECK(identity == &outer.unknown && outer.refs == 3);
    CHECK(DROP(identity) == 2);
    CHECK(publicInterface->pVTbl->AddRef(publicInterface) == 3);
    CHECK(DROP(publicInterface) == 2);
    CHECK(outer.inner->pVTbl->AddRef(outer.inner) == 2 && outer.refs == 2);
    CHECK(DROP(outer.inner) == 1 && outer.refs == 2);
    CHECK(DROP(&outer.unknown) == 1 && outer.destroyed == 0);
    if (isLab1) {
        IEcoHeapSort* heap = 0;
        CHECK(QUERY(publicInterface, &IID_IEcoHeapSort, &heap) == 0 && outer.refs == 2);
        CHECK(CheckLegacy(heap, (IEcoSortAndSearch*)publicInterface));
        CHECK(DROP(heap) == 1);
    }
    else CHECK(((IEcoCalculatorX*)publicInterface)->pVTbl->Addition((IEcoCalculatorX*)publicInterface, 3, 5) == 8);
    CHECK(DROP(publicInterface) == 0 && outer.destroyed == 1);
    CHECK(ProbeClean(&p));
    return 1;
}

static int TestStandaloneLab1(IEcoMemoryAllocator1* memory) {
    Probe p;
    IEcoUnknown* unknown = 0;
    IEcoHeapSort* heap = 0;
    IEcoSortAndSearch* sort = 0;
    IEcoComponentFactory* factory = GetIEcoComponentFactoryPtr_A3A5BD4760D34C1691719DF4D8D41318;
    ProbeInit(&p, memory);
    CHECK(factory->pVTbl->Alloc(factory, UNKNOWN(&p.system), 0,
        &IID_IEcoUnknown, (void**)&unknown) == 0);
    CHECK(QUERY(unknown, &IID_IEcoHeapSort, &heap) == 0 && UNKNOWN(heap) == unknown);
    CHECK(QUERY(unknown, &IID_IEcoSortAndSearch, &sort) == 0);
    CHECK(CheckLegacy(heap, sort));
    CHECK(DROP(unknown) == 2);
    CHECK(DROP(heap) == 1);
    CHECK(DROP(sort) == 0 && ProbeClean(&p));
    return 1;
}

static int CheckActualPointers(IEcoLab2* lab) {
    CEcoLab2* object = (CEcoLab2*)lab;
    IEcoCalculatorX* x = 0;
    IEcoHeapSort* heap = 0;
    IEcoSortAndSearch* sort = 0;
    IEcoUnknown* other = 0;
    CHECK(QUERY(lab, &IID_IEcoCalculatorX, &x) == 0);
    CHECK(QUERY(lab, &IID_IEcoHeapSort, &heap) == 0);
    CHECK(QUERY(lab, &IID_IEcoSortAndSearch, &sort) == 0);
    if (object->config.aggregateX) {
        CEcoCalculator* b = (CEcoCalculator*)((unsigned char*)object->aggregatedX - offsetof(CEcoCalculator, inner));
        CHECK((void*)x == (void*)&b->x && (void*)x != (void*)&object->x);
        CHECK(b->refs == 1 && b->controller == UNKNOWN(lab));
    }
    else {
        CHECK((void*)x == (void*)&object->x && x != object->containedX);
        CHECK(QUERY(object->containedX, &IID_IEcoUnknown, &other) == 0 && other != UNKNOWN(lab));
        DROP(other);
    }
    if (object->config.aggregateLab1) {
        CEcoHeapSort_D8D41318* inner = (CEcoHeapSort_D8D41318*)((unsigned char*)object->aggregatedLab1 -
            offsetof(CEcoHeapSort_D8D41318, m_pVTblINondelegatingUnknown));
        CHECK((void*)heap == (void*)&inner->m_pVTblIEcoHeapSort);
        CHECK((void*)sort == (void*)&inner->m_pVTblIEcoSortAndSearch);
        CHECK(inner->m_cRef == 1 && inner->m_pIUnkOuter == UNKNOWN(lab));
    }
    else {
        CHECK(heap != object->containedLab1 && sort != object->containedSort);
        CHECK(QUERY(object->containedLab1, &IID_IEcoUnknown, &other) == 0 && other != UNKNOWN(lab));
        DROP(other);
    }
    CHECK(CheckLegacy(heap, sort));
    DROP(sort); DROP(heap); DROP(x);
    return 1;
}

static int TestRecipe(IEcoLab2Factory* factory, IEcoMemoryAllocator1* memory, EcoLab2Config* config) {
    Probe p;
    IEcoLab2* lab = 0;
    IEcoCalculatorX* x = 0;
    IEcoCalculatorY* y = 0;
    EcoLab2Config actual;
    unsigned survivor;
    /* Each public interface is the sole surviving reference in turn. */
    for (survivor = 0; survivor < COUNT(publicIDs); ++survivor) {
        void* last = 0;
        ProbeInit(&p, memory);
        CHECK(factory->pVTbl->AllocWithConfig(factory, (IEcoUnknown*)&p.system, config,
            &IID_IEcoLab2, (void**)&lab) == 0);
        CHECK(lab->pVTbl->GetConfiguration(lab, &actual) == 0);
        CHECK(IsEqualUGUID(&actual.calculatorX, &config->calculatorX));
        CHECK(IsEqualUGUID(&actual.calculatorY, &config->calculatorY));
        CHECK(actual.aggregateX == config->aggregateX && actual.aggregateLab1 == config->aggregateLab1);
        CHECK(Matrix(lab, publicIDs, COUNT(publicIDs)));
        CHECK(CheckActualPointers(lab));
        CHECK(QUERY(lab, &IID_IEcoCalculatorX, &x) == 0);
        CHECK(QUERY(x, &IID_IEcoCalculatorY, &y) == 0);
        CHECK(CheckArithmetic(x, y));
        DROP(y); DROP(x);
        CHECK(QUERY(lab, publicIDs[survivor], &last) == 0);
        CHECK(DROP(lab) == 1 && p.live != 0);
        CHECK(Matrix(last, publicIDs, COUNT(publicIDs)));
        CHECK(DROP(last) == 0);
        CHECK(ProbeClean(&p));
    }
    ++recipes;
    return 1;
}

static int TestFailures(IEcoLab2Factory* factory, IEcoMemoryAllocator1* memory, EcoLab2Config* config) {
    Probe p;
    IEcoLab2* lab = 0;
    unsigned allocations, queries, i, type;
    int16_t result;
    ProbeInit(&p, memory);
    CHECK(factory->pVTbl->AllocWithConfig(factory, UNKNOWN(&p.system), config,
        &IID_IEcoLab2, (void**)&lab) == 0);
    allocations = p.allocations; queries = p.queries;
    DROP(lab);
    CHECK(ProbeClean(&p));
    for (type = 0; type < 2; ++type) {
        for (i = 1; i <= (type == 0 ? allocations : queries); ++i) {
            ProbeInit(&p, memory);
            if (type == 0) p.failAllocation = i;
            else p.failQuery = i;
            lab = (IEcoLab2*)factory;
            result = factory->pVTbl->AllocWithConfig(factory, UNKNOWN(&p.system), config,
                &IID_IEcoLab2, (void**)&lab);
            if (result == 0) {
                /* D may legitimately fall back from B to A after a failure. */
                CHECK(lab != 0); DROP(lab);
            }
            else CHECK(lab == 0);
            CHECK(ProbeClean(&p));
            ++faultCases;
        }
    }
    /* A late QueryInterface failure must destroy the entire initialized tree. */
    ProbeInit(&p, memory);
    lab = (IEcoLab2*)factory;
    CHECK(factory->pVTbl->AllocWithConfig(factory, UNKNOWN(&p.system), config,
        &GID_IEcoSystem, (void**)&lab) == ERR_ECO_NOINTERFACE && lab == 0);
    CHECK(ProbeClean(&p));
    return 1;
}

static int TestNested(IEcoMemoryAllocator1* memory) {
    Probe p;
    IEcoCalculatorX* x = 0;
    IEcoCalculatorY* y = 0;
    IEcoCalculatorX* actualX = 0;
    CEcoCalculator* object;
    CEcoCalculator* b;
    IEcoUnknown* id = 0;
    ProbeInit(&p, memory);
    p.missing = &CID_EcoCalculatorB;
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoCalculatorD, 0,
        &IID_IEcoCalculatorX, (void**)&x) == 0);
    object = (CEcoCalculator*)x;
    CHECK(object->containedX != x);
    CHECK(QUERY(object->containedX, &IID_IEcoUnknown, &id) == 0 && id != UNKNOWN(x));
    DROP(id);
    CHECK(CheckArithmetic(x, 0));
    DROP(x);
    CHECK(ProbeClean(&p));
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoCalculatorE, 0,
        &IID_IEcoCalculatorY, (void**)&y) != 0 && y == 0);
    CHECK(ProbeClean(&p));
    ProbeInit(&p, memory);
    CHECK(p.bus.pVTbl->QueryComponent(&p.bus, &CID_EcoCalculatorE, 0,
        &IID_IEcoCalculatorY, (void**)&y) == 0);
    object = (CEcoCalculator*)((unsigned char*)y - offsetof(CEcoCalculator, y));
    b = (CEcoCalculator*)((unsigned char*)object->aggregatedB - offsetof(CEcoCalculator, inner));
    CHECK(QUERY(y, &IID_IEcoCalculatorX, &actualX) == 0);
    CHECK((void*)actualX == (void*)&b->x && b->controller == UNKNOWN(y) && b->refs == 1);
    CHECK(DROP(y) == 1);
    CHECK(QUERY(actualX, &IID_IEcoCalculatorY, &y) == 0);
    CHECK(CheckArithmetic(actualX, y));
    DROP(y);
    CHECK(DROP(actualX) == 0 && ProbeClean(&p));
    return 1;
}

static int RunTests(IEcoUnknown* system, IEcoInterfaceBus1* bus, IEcoMemoryAllocator1* memory) {
    IEcoLab2Factory* configured = 0;
    IEcoComponentFactory* labFactory = GetIEcoComponentFactoryPtr_7414119208E64736AB0291D080C56228;
    IEcoComponentFactory* factories[] = {
        GetIEcoComponentFactoryPtr_4828F6552E4540E78121EBD220DC360E,
        GetIEcoComponentFactoryPtr_AE202E543CE54550899603BD70C62565,
        GetIEcoComponentFactoryPtr_3A8E44677E82475CB4A3719ED8397E61,
        GetIEcoComponentFactoryPtr_872FEF1DE3314B87AD44D1E7C232C2F0,
        GetIEcoComponentFactoryPtr_A3A5BD4760D34C1691719DF4D8D41318,
        GetIEcoComponentFactoryPtr_7414119208E64736AB0291D080C56228,
        GetIEcoComponentFactoryPtr_53884AFC93C448ECAA929C8D3A562281
    };
    const UGUID* cids[] = {&CID_EcoCalculatorA, &CID_EcoCalculatorB, &CID_EcoCalculatorD,
        &CID_EcoCalculatorE, &CID_EcoHeapSort, &CID_EcoLab2, &CID_EcoList1};
    EcoLab2Config config;
    IEcoLab2* lab = 0;
    IEcoUnknown* factoryIdentity = 0;
    void* invalid;
    unsigned i, j, aggregate;
    for (i = 0; i < COUNT(cids); ++i)
        CHECK(bus->pVTbl->RegisterComponent(bus, cids[i], UNKNOWN(factories[i])) == 0);
    CHECK(TestCalculator(bus, &CID_EcoCalculatorA,
#ifdef ECO_TEST_PROVIDER_C
        1
#else
        0
#endif
    ));
    CHECK(TestCalculator(bus, &CID_EcoCalculatorB, 0));
    CHECK(TestCalculator(bus, &CID_EcoCalculatorD, 1));
    CHECK(TestCalculator(bus, &CID_EcoCalculatorE, 1));
    CHECK(TestAggregate(factories[1], memory, &IID_IEcoCalculatorX, 0));
    CHECK(TestAggregate(factories[4], memory, &IID_IEcoSortAndSearch, 1));
    CHECK(TestStandaloneLab1(memory));
    CHECK(TestNested(memory));
    CHECK(QUERY(labFactory, &IID_IEcoLab2Factory, &configured) == 0);
    CHECK(QUERY(configured, &IID_IEcoUnknown, &factoryIdentity) == 0 && factoryIdentity == UNKNOWN(labFactory));
    DROP(factoryIdentity);
    /* Default creation through the real Eco bus, requested via each interface. */
    for (i = 0; i < COUNT(publicIDs); ++i) {
        void* initial = 0;
        CHECK(bus->pVTbl->QueryComponent(bus, &CID_EcoLab2, 0, publicIDs[i], &initial) == 0);
        CHECK(Matrix(initial, publicIDs, COUNT(publicIDs)));
        DROP(initial);
    }
    for (aggregate = 0; aggregate < 2; ++aggregate) {
        for (i = 0; i < 4; ++i) {
            for (j = 0; j < 2; ++j) {
                config.calculatorX = *cids[i];
                config.calculatorY = *cids[j + 2];
                config.aggregateX = 0;
                config.aggregateLab1 = (uint8_t)aggregate;
                CHECK(TestRecipe(configured, memory, &config));
                CHECK(TestFailures(configured, memory, &config));
            }
        }
        for (j = 0; j < 2; ++j) {
            config.calculatorX = CID_EcoCalculatorB;
            config.calculatorY = *cids[j + 2];
            config.aggregateX = 1; config.aggregateLab1 = (uint8_t)aggregate;
            CHECK(TestRecipe(configured, memory, &config));
            CHECK(TestFailures(configured, memory, &config));
        }
    }
#ifdef ECO_TEST_PROVIDER_C
    config.calculatorX = CID_EcoCalculatorC; config.calculatorY = CID_EcoCalculatorC;
    config.aggregateX = 0; config.aggregateLab1 = 1;
    CHECK(TestRecipe(configured, memory, &config));
    CHECK(TestFailures(configured, memory, &config));
#endif
    config.calculatorX = CID_EcoCalculatorA; config.aggregateX = 1;
    invalid = labFactory;
    CHECK(configured->pVTbl->AllocWithConfig(configured, system, &config,
        &IID_IEcoLab2, &invalid) == ERR_ECO_NOAGGREGATION && invalid == 0);
    config.aggregateX = 2;
    CHECK(configured->pVTbl->AllocWithConfig(configured, system, &config,
        &IID_IEcoLab2, &invalid) == ERR_ECO_INVALIDARG && invalid == 0);
    CHECK(configured->pVTbl->AllocWithConfig(configured, system, 0,
        &IID_IEcoLab2, &invalid) == ERR_ECO_POINTER && invalid == 0);
    /* Factories must reject invalid inputs and prohibited aggregation before allocation. */
    for (i = 0; i < COUNT(factories) - 1; ++i) {
        invalid = system;
        CHECK(factories[i]->pVTbl->Alloc(factories[i], 0, 0,
            &IID_IEcoUnknown, &invalid) == ERR_ECO_POINTER && invalid == 0);
        CHECK(factories[i]->pVTbl->Alloc(factories[i], system, 0,
            0, &invalid) == ERR_ECO_POINTER && invalid == 0);
        CHECK(factories[i]->pVTbl->Alloc(factories[i], system, 0,
            &IID_IEcoUnknown, 0) == ERR_ECO_POINTER);
        if (i != 1 && i != 4) {
            invalid = system;
            CHECK(factories[i]->pVTbl->Alloc(factories[i], system, system,
                &IID_IEcoUnknown, &invalid) == ERR_ECO_NOAGGREGATION && invalid == 0);
        }
    }
    CHECK(bus->pVTbl->QueryComponent(bus, &CID_EcoLab2, 0, &IID_IEcoLab2, (void**)&lab) == 0);
    CHECK(lab->pVTbl->GetConfiguration(lab, 0) == ERR_ECO_POINTER);
    DROP(lab);
    DROP(configured);
    for (i = COUNT(cids); i > 0; --i) CHECK(bus->pVTbl->UnRegisterComponent(bus, cids[i-1]) == 0);
    printf("PASS: %u recipes, %u interface matrices, %u injected failures; identity, real aggregate pointers, lifetime and cleanup verified\n",
        recipes, matrices, faultCases);
    return 1;
}

int16_t EcoMain(IEcoUnknown* system) {
    IEcoSystem1* sys = 0;
    IEcoInterfaceBus1* bus = 0;
    IEcoMemoryAllocator1* memory = 0;
    int ok = 0;
    if (system == 0) return ERR_ECO_POINTER;
    if (QUERY(system, &GID_IEcoSystem, &sys) != 0) goto Done;
    if (QUERY(sys, &IID_IEcoInterfaceBus1, &bus) != 0) goto Done;
    if (bus->pVTbl->QueryComponent(bus, &CID_EcoMemoryManager1, 0,
        &IID_IEcoMemoryAllocator1, (void**)&memory) != 0) goto Done;
    ok = RunTests(system, bus, memory);
Done:
    if (memory != 0) DROP(memory);
    if (bus != 0) DROP(bus);
    if (sys != 0) DROP(sys);
    return ok ? ERR_ECO_SUCCESS : ERR_ECO_FAIL;
}
