#include "CEcoLab2.h"
#include "CEcoACOMFactory.h"
#include "IdEcoCalculatorB.h"
#include "IdEcoCalculatorE.h"
#include <stddef.h>

typedef struct CEcoLab2Factory {
    CEcoACOMFactory base;
    IEcoLab2FactoryVTbl* configured;
} CEcoLab2Factory;

static int16_t Allocate(IEcoUnknown* system, IEcoUnknown* outer, const UGUID* iid, void** out) {
    EcoLab2Config config;
    if (outer != 0) return ERR_ECO_NOAGGREGATION;
    config.calculatorX = CID_EcoCalculatorB;
    config.calculatorY = CID_EcoCalculatorE;
    config.aggregateX = 1;
    config.aggregateLab1 = 1;
    return CEcoLab2_Create(system, &config, iid, out);
}
static int16_t ECOCALLMETHOD Lab2FactoryQuery(IEcoComponentFactory* me, const UGUID* iid, void** out) {
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (me == 0 || iid == 0) return ERR_ECO_POINTER;
    if (IsEqualUGUID(iid, &IID_IEcoLab2Factory)) {
        *out = &((CEcoLab2Factory*)me)->configured;
        FactoryAddRef(me);
        return ERR_ECO_SUCCESS;
    }
    return FactoryQuery(me, iid, out);
}
static IEcoComponentFactory* Base(IEcoLab2Factory* me) {
    return (IEcoComponentFactory*)((unsigned char*)me - offsetof(CEcoLab2Factory, configured));
}
static int16_t ECOCALLMETHOD ConfigQuery(IEcoLab2Factory* me, const UGUID* iid, void** out) {
    if (me == 0) { if (out != 0) *out = 0; return ERR_ECO_POINTER; }
    return Lab2FactoryQuery(Base(me), iid, out);
}
static uint32_t ECOCALLMETHOD ConfigAddRef(IEcoLab2Factory* me) {
    return me == 0 ? (uint32_t)-1 : FactoryAddRef(Base(me));
}
static uint32_t ECOCALLMETHOD ConfigRelease(IEcoLab2Factory* me) {
    return me == 0 ? (uint32_t)-1 : FactoryRelease(Base(me));
}
static int16_t ECOCALLMETHOD AllocateWithConfig(IEcoLab2Factory* me, IEcoUnknown* system,
                                               const EcoLab2Config* config,
                                               const UGUID* iid, void** out) {
    if (me == 0) { if (out != 0) *out = 0; return ERR_ECO_POINTER; }
    return CEcoLab2_Create(system, config, iid, out);
}
static IEcoComponentFactoryVTbl factoryTable = {
    Lab2FactoryQuery, FactoryAddRef, FactoryRelease, FactoryAlloc, FactoryInit,
    FactoryName, FactoryVersion, FactoryManufacturer
};
static IEcoLab2FactoryVTbl configTable = { ConfigQuery, ConfigAddRef, ConfigRelease, AllocateWithConfig };
static CEcoLab2Factory factory = { { &factoryTable, 1, "Eco.Lab2", Allocate }, &configTable };
#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void) {
    return (IEcoComponentFactory*)&factory;
}
#elif defined(ECO_LIB)
IEcoComponentFactory* GetIEcoComponentFactoryPtr_7414119208E64736AB0291D080C56228 =
    (IEcoComponentFactory*)&factory;
#endif
