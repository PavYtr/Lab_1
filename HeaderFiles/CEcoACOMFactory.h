/* Private helpers for the new components; no libc or alternative runtime. */
#ifndef C_ECO_ACOM_FACTORY_H
#define C_ECO_ACOM_FACTORY_H
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1.h"

typedef int16_t (*EcoAllocateInstance)(IEcoUnknown*, IEcoUnknown*, const UGUID*, void**);
typedef struct CEcoACOMFactory {
    IEcoComponentFactoryVTbl* vtable;
    uint32_t refs;
    char_t* name;
    EcoAllocateInstance allocate;
} CEcoACOMFactory;

static uint32_t ECOCALLMETHOD FactoryAddRef(IEcoComponentFactory* me) {
    if (me == 0) return (uint32_t)-1;
    return ++((CEcoACOMFactory*)me)->refs;
}
static uint32_t ECOCALLMETHOD FactoryRelease(IEcoComponentFactory* me) {
    if (me == 0) return (uint32_t)-1;
    /* Factories have static storage, just like the existing Eco factory. */
    return --((CEcoACOMFactory*)me)->refs;
}
static int16_t ECOCALLMETHOD FactoryQuery(IEcoComponentFactory* me, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (me == 0 || iid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(iid, &IID_IEcoUnknown) && !IsEqualUGUID(iid, &IID_IEcoComponentFactory))
        return ERR_ECO_NOINTERFACE;
    *out = me;
    FactoryAddRef(me);
    return ERR_ECO_SUCCESS;
}
static int16_t ECOCALLMETHOD FactoryAlloc(IEcoComponentFactory* me, IEcoUnknown* system,
                                        IEcoUnknown* outer, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (me == 0 || system == 0 || iid == 0) return ERR_ECO_POINTER;
    return ((CEcoACOMFactory*)me)->allocate(system, outer, iid, out);
}
static int16_t ECOCALLMETHOD FactoryInit(IEcoComponentFactory* me, IEcoUnknown* system, void* instance) {
    if (me == 0 || system == 0 || instance == 0) return ERR_ECO_POINTER;
    /* Alloc returns a completely initialized instance. Reinitialization is forbidden. */
    return ERR_ECO_INVALIDARG;
}
static char_t* ECOCALLMETHOD FactoryName(IEcoComponentFactory* me) {
    return me == 0 ? 0 : ((CEcoACOMFactory*)me)->name;
}
static char_t* ECOCALLMETHOD FactoryVersion(IEcoComponentFactory* me) {
    return me == 0 ? 0 : "1.0.0.0";
}
static char_t* ECOCALLMETHOD FactoryManufacturer(IEcoComponentFactory* me) {
    return me == 0 ? 0 : "Eco education";
}
#endif
