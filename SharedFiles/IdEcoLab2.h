#ifndef ID_ECO_LAB2_H
#define ID_ECO_LAB2_H
#include "IEcoLab2.h"
#include "IEcoLab2Factory.h"
static const UGUID CID_EcoLab2 = {0x01, 0x10,
    {0x74,0x14,0x11,0x92,0x08,0xE6,0x47,0x36,0xAB,0x02,0x91,0xD0,0x80,0xC5,0x62,0x28}};
#ifdef ECO_DLL
ECO_EXPORT IEcoComponentFactory* ECOCALLMETHOD GetIEcoComponentFactoryPtr(void);
#elif defined(ECO_LIB)
extern IEcoComponentFactory* GetIEcoComponentFactoryPtr_7414119208E64736AB0291D080C56228;
#endif
#endif
