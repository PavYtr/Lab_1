#ifndef C_ECO_ACOM_SERVICES_H
#define C_ECO_ACOM_SERVICES_H
#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "IdEcoMemoryManager1.h"

static int16_t AcquireServices(IEcoUnknown* system, IEcoMemoryAllocator1** memory,
                              IEcoInterfaceBus1** bus) {
    IEcoSystem1* sys = 0;
    IEcoInterfaceBus1MemExt* extension = 0;
    UGUID manager = CID_EcoMemoryManager1;
    int16_t result;
    *memory = 0;
    *bus = 0;
    if (system == 0) return ERR_ECO_POINTER;
    result = system->pVTbl->QueryInterface(system, &GID_IEcoSystem, (void**)&sys);
    if (result != 0 || sys == 0) return ERR_ECO_NOSYSTEM;
    result = sys->pVTbl->QueryInterface(sys, &IID_IEcoInterfaceBus1, (void**)bus);
    sys->pVTbl->Release(sys);
    if (result != 0 || *bus == 0) return ERR_ECO_NOBUS;
    result = (*bus)->pVTbl->QueryInterface(*bus, &IID_IEcoInterfaceBus1MemExt, (void**)&extension);
    if (result == 0 && extension != 0) {
        manager = *extension->pVTbl->get_Manager(extension);
        extension->pVTbl->Release(extension);
    }
    result = (*bus)->pVTbl->QueryComponent(*bus, &manager, 0,
        &IID_IEcoMemoryAllocator1, (void**)memory);
    if (result != 0 || *memory == 0) {
        (*bus)->pVTbl->Release(*bus);
        *bus = 0;
        return ERR_ECO_GET_MEMORY_ALLOCATOR;
    }
    return ERR_ECO_SUCCESS;
}

#endif
