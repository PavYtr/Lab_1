/* ACOM calculators A-E, following the roles of InsideACOM Lessons 02/03/05/06/07.
 * The ABI headers and original CIDs are retained. Build this translation unit
 * five times with ECO_CALCULATOR_KIND=1..5; each output is a real Eco component.
 */
#include "CEcoCalculator.h"
#include "CEcoACOMServices.h"
#include "CEcoACOMFactory.h"
#include "IdEcoCalculatorA.h"
#include "IdEcoCalculatorB.h"
#include <stddef.h>

#if ECO_CALCULATOR_KIND == 1 || ECO_CALCULATOR_KIND == 3
#define FACTORY_SYMBOL GetIEcoComponentFactoryPtr_4828F6552E4540E78121EBD220DC360E
#elif ECO_CALCULATOR_KIND == 2
#define FACTORY_SYMBOL GetIEcoComponentFactoryPtr_AE202E543CE54550899603BD70C62565
#elif ECO_CALCULATOR_KIND == 4
#define FACTORY_SYMBOL GetIEcoComponentFactoryPtr_3A8E44677E82475CB4A3719ED8397E61
#elif ECO_CALCULATOR_KIND == 5
#define FACTORY_SYMBOL GetIEcoComponentFactoryPtr_872FEF1DE3314B87AD44D1E7C232C2F0
#else
#error Select ECO_CALCULATOR_KIND=1..5
#endif

#define FROM(me, field) ((CEcoCalculator*)((unsigned char*)(me) - offsetof(CEcoCalculator, field)))

static void Delete(CEcoCalculator* object) {
    IEcoMemoryAllocator1* memory = object->memory;
    if (object->containedX != 0) object->containedX->pVTbl->Release(object->containedX);
    if (object->aggregatedB != 0) object->aggregatedB->pVTbl->Release(object->aggregatedB);
    memory->pVTbl->Free(memory, object);
    memory->pVTbl->Release(memory);
}
static uint32_t LocalAddRef(CEcoCalculator* object) { return ++object->refs; }
static uint32_t LocalRelease(CEcoCalculator* object) {
    if (--object->refs == 0) { Delete(object); return 0; }
    return object->refs;
}

static IEcoUnknown* Identity(CEcoCalculator* object) {
#if ECO_CALCULATOR_KIND == 2
    return (IEcoUnknown*)&object->inner;
#elif ECO_CALCULATOR_KIND == 5
    return (IEcoUnknown*)&object->y;
#else
    return (IEcoUnknown*)&object->x;
#endif
}
static int16_t LocalQuery(CEcoCalculator* object, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (object == 0 || iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = Identity(object);
        LocalAddRef(object);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(iid, &IID_IEcoCalculatorX)) {
#if ECO_CALCULATOR_KIND == 5
        /* Return B's actual X, never a forwarding X implemented by E. */
        return object->aggregatedB->pVTbl->QueryInterface(object->aggregatedB, iid, out);
#else
        *out = &object->x;
#endif
    }
#if ECO_CALCULATOR_KIND >= 3
    else if (IsEqualUGUID(iid, &IID_IEcoCalculatorY)) *out = &object->y;
#endif
    else return ERR_ECO_NOINTERFACE;
    /* An exposed B.X reference belongs to the outer controller. */
    if (object->controller != 0) object->controller->pVTbl->AddRef(object->controller);
    else LocalAddRef(object);
    return ERR_ECO_SUCCESS;
}
static int16_t PublicQuery(CEcoCalculator* object, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (object == 0 || iid == 0) return ERR_ECO_POINTER;
    if (object->controller != 0)
        return object->controller->pVTbl->QueryInterface(object->controller, iid, out);
    return LocalQuery(object, iid, out);
}
static uint32_t PublicAddRef(CEcoCalculator* object) {
    if (object->controller != 0) return object->controller->pVTbl->AddRef(object->controller);
    return LocalAddRef(object);
}
static uint32_t PublicRelease(CEcoCalculator* object) {
    if (object->controller != 0) return object->controller->pVTbl->Release(object->controller);
    return LocalRelease(object);
}

/* Typed receivers avoid hard-coded pointer-size offsets and vtable casts. */
#define UNKNOWN_METHODS(prefix, type, field) \
static int16_t ECOCALLMETHOD prefix##Query(type* me, const UGUID* iid, void** out) { \
    if (me == 0) { if (out != 0) *out = 0; return ERR_ECO_POINTER; } \
    return PublicQuery(FROM(me, field), iid, out); \
} \
static uint32_t ECOCALLMETHOD prefix##AddRef(type* me) { \
    return me == 0 ? (uint32_t)-1 : PublicAddRef(FROM(me, field)); \
} \
static uint32_t ECOCALLMETHOD prefix##Release(type* me) { \
    return me == 0 ? (uint32_t)-1 : PublicRelease(FROM(me, field)); \
}
UNKNOWN_METHODS(X, IEcoCalculatorX, x)
UNKNOWN_METHODS(Y, IEcoCalculatorY, y)

static int32_t ECOCALLMETHOD Addition(IEcoCalculatorX* me, int16_t a, int16_t b) {
    if (me == 0) return -1;
#if ECO_CALCULATOR_KIND == 4
    return FROM(me, x)->containedX->pVTbl->Addition(FROM(me, x)->containedX, a, b);
#else
    return (int32_t)a + (int32_t)b;
#endif
}
static int16_t ECOCALLMETHOD Subtraction(IEcoCalculatorX* me, int16_t a, int16_t b) {
    if (me == 0) return -1;
#if ECO_CALCULATOR_KIND == 4
    return FROM(me, x)->containedX->pVTbl->Subtraction(FROM(me, x)->containedX, a, b);
#else
    /* The original ABI returns int16_t; conversion follows the Linux GCC ABI. */
    return (int16_t)((int32_t)a - (int32_t)b);
#endif
}
static int32_t ECOCALLMETHOD Multiplication(IEcoCalculatorY* me, int16_t a, int16_t b) {
    if (me == 0) return -1;
    return (int32_t)a * (int32_t)b;
}
static int16_t ECOCALLMETHOD Division(IEcoCalculatorY* me, int16_t a, int16_t b) {
    /* Preserve the teaching ABI (no error out parameter). Define b=0 as 0. */
    if (me == 0) return -1;
    if (b == 0) return 0;
    return (int16_t)((int32_t)a / (int32_t)b);
}
static int16_t ECOCALLMETHOD InnerQuery(IEcoUnknown* me, const UGUID* iid, void** out) {
    if (me == 0) { if (out != 0) *out = 0; return ERR_ECO_POINTER; }
    return LocalQuery(FROM(me, inner), iid, out);
}
static uint32_t ECOCALLMETHOD InnerAddRef(IEcoUnknown* me) {
    return me == 0 ? (uint32_t)-1 : LocalAddRef(FROM(me, inner));
}
static uint32_t ECOCALLMETHOD InnerRelease(IEcoUnknown* me) {
    return me == 0 ? (uint32_t)-1 : LocalRelease(FROM(me, inner));
}
static IEcoCalculatorXVTbl xTable = { XQuery, XAddRef, XRelease, Addition, Subtraction };
static IEcoCalculatorYVTbl yTable = { YQuery, YAddRef, YRelease, Multiplication, Division };
static IEcoUnknownVTbl innerTable = { InnerQuery, InnerAddRef, InnerRelease };

static int16_t Allocate(IEcoUnknown* system, IEcoUnknown* outer, const UGUID* iid, void** out) {
    CEcoCalculator* object;
    IEcoMemoryAllocator1* memory = 0;
    IEcoInterfaceBus1* bus = 0;
    int16_t result;
    if (outer != 0) {
#if ECO_CALCULATOR_KIND == 2
        if (!IsEqualUGUID(iid, &IID_IEcoUnknown)) return ERR_ECO_NOAGGREGATION;
#else
        return ERR_ECO_NOAGGREGATION;
#endif
    }
    result = AcquireServices(system, &memory, &bus);
    if (result != 0) return result;
    object = (CEcoCalculator*)memory->pVTbl->Alloc(memory, sizeof(*object));
    if (object == 0) {
        bus->pVTbl->Release(bus);
        memory->pVTbl->Release(memory);
        return ERR_ECO_OUTOFMEMORY;
    }
    object->x = &xTable;
    object->y = &yTable;
    object->inner = &innerTable;
    object->refs = 1;
    object->memory = memory;
    object->controller = outer; /* borrowed, never AddRef */
    object->containedX = 0;
    object->aggregatedB = 0;
#if ECO_CALCULATOR_KIND == 4
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoCalculatorB, 0,
        &IID_IEcoCalculatorX, (void**)&object->containedX);
    if (result != 0)
        result = bus->pVTbl->QueryComponent(bus, &CID_EcoCalculatorA, 0,
            &IID_IEcoCalculatorX, (void**)&object->containedX);
#elif ECO_CALCULATOR_KIND == 5
    result = bus->pVTbl->QueryComponent(bus, &CID_EcoCalculatorB, Identity(object),
        &IID_IEcoUnknown, (void**)&object->aggregatedB);
#endif
    bus->pVTbl->Release(bus);
    if (result == 0) result = LocalQuery(object, iid, out);
    LocalRelease(object); /* always release the creation reference privately */
    return result;
}
static IEcoComponentFactoryVTbl factoryTable = {
    FactoryQuery, FactoryAddRef, FactoryRelease, FactoryAlloc, FactoryInit,
    FactoryName, FactoryVersion, FactoryManufacturer
};
#if ECO_CALCULATOR_KIND == 1
#define COMPONENT_NAME "Eco.CalculatorA"
#elif ECO_CALCULATOR_KIND == 2
#define COMPONENT_NAME "Eco.CalculatorB"
#elif ECO_CALCULATOR_KIND == 3
#define COMPONENT_NAME "Eco.CalculatorC"
#elif ECO_CALCULATOR_KIND == 4
#define COMPONENT_NAME "Eco.CalculatorD"
#else
#define COMPONENT_NAME "Eco.CalculatorE"
#endif
static CEcoACOMFactory factory = { &factoryTable, 1, COMPONENT_NAME, Allocate };
#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void) {
    return (IEcoComponentFactory*)&factory;
}
#elif defined(ECO_LIB)
IEcoComponentFactory* FACTORY_SYMBOL = (IEcoComponentFactory*)&factory;
#endif
