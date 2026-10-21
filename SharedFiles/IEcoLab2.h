#ifndef I_ECO_LAB2_H
#define I_ECO_LAB2_H
#include "IEcoBase1.h"

/* The topology is selected at creation and remains immutable. A and C share
 * their original provider CID; link/register exactly one version at a time. */
typedef struct EcoLab2Config {
    UGUID calculatorX;
    UGUID calculatorY;
    uint8_t aggregateX;    /* 0: containment, 1: aggregation (B only) */
    uint8_t aggregateLab1; /* 0: containment, 1: aggregation */
} EcoLab2Config;

static const UGUID IID_IEcoLab2 = {0x01, 0x10,
    {0x25,0x68,0xB6,0xAC,0x02,0x51,0x4C,0x18,0xA9,0x64,0x88,0x7C,0xCE,0xE4,0x29,0xC2}};
typedef struct IEcoLab2* IEcoLab2Ptr_t;
typedef struct IEcoLab2VTbl {
    int16_t (ECOCALLMETHOD *QueryInterface)(IEcoLab2Ptr_t, const UGUID*, void**);
    uint32_t (ECOCALLMETHOD *AddRef)(IEcoLab2Ptr_t);
    uint32_t (ECOCALLMETHOD *Release)(IEcoLab2Ptr_t);
    int16_t (ECOCALLMETHOD *GetConfiguration)(IEcoLab2Ptr_t, EcoLab2Config*);
} IEcoLab2VTbl;
interface IEcoLab2 { IEcoLab2VTbl* pVTbl; } IEcoLab2;
#endif
