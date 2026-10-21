#ifndef I_ECO_LAB2_FACTORY_H
#define I_ECO_LAB2_FACTORY_H
#include "IEcoLab2.h"

/* Additional factory interface: no mutable global configuration, no changes to
 * IEcoComponentFactory's contract or to an already created object's interfaces. */
static const UGUID IID_IEcoLab2Factory = {0x01, 0x10,
    {0x61,0x25,0xD8,0x30,0x44,0xB3,0x4B,0x42,0xAF,0x1F,0x20,0xE6,0xBC,0xC1,0x28,0x21}};
typedef struct IEcoLab2Factory* IEcoLab2FactoryPtr_t;
typedef struct IEcoLab2FactoryVTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab2FactoryPtr_t, const UGUID*, void**);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab2FactoryPtr_t);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab2FactoryPtr_t);
    int16_t (ECOCALLMETHOD *AllocWithConfig)(IEcoLab2FactoryPtr_t, IEcoUnknown*,
        const EcoLab2Config*, const UGUID*, void**);
} IEcoLab2FactoryVTbl;
interface IEcoLab2Factory { IEcoLab2FactoryVTbl* pVTbl; } IEcoLab2Factory;
#endif
