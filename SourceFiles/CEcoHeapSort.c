/*
 * <character encoding>
 *   Cyrillic (UTF-8 with signature) - Codepage 65001
 * </character encoding>
 *
 * <summary>
 *   CEcoHeapSort_D8D41318
 * </summary>
 *
 * <description>
 *   This source code describes the implementation of the interfaces for CEcoHeapSort_D8D41318
 * </description>
 *
 * <author>
 *   Copyright (c) 2026 PavYtr. All rights reserved.
 * </author>
 *
 */


#include "IEcoSystem1.h"
#include "IEcoInterfaceBus1.h"
#include "IEcoInterfaceBus1MemExt.h"
#include "CEcoHeapSort.h"
#include "CEcoHeapSortEnumConnectionPoints.h"
#include "IEcoHeapSortEvents.h"
#include <stddef.h>
/*
 *
 * <summary>
 *   QueryInterface Function
 * </summary>
 *
 * <description>
 *   QueryInterface function for the IEcoHeapSort interface
 * </description>
 *
 */
static int16_t ECOCALLMETHOD CEcoHeapSort_D8D41318_QueryInterface(/* in */ IEcoHeapSortPtr_t me, /* in */ const UGUID* riid, /* out */ void** ppv) {
    CEcoHeapSort_D8D41318* pCMe = (CEcoHeapSort_D8D41318*)me;

    /* Pointer Validation */
    if (ppv == 0) {
        return ERR_ECO_POINTER;
    }
    *ppv = 0;
    if (me == 0 || riid == 0) {
        return ERR_ECO_POINTER;
    }

    if (pCMe->m_pIUnkOuter != 0) {
        return pCMe->m_pIUnkOuter->pVTbl->QueryInterface(pCMe->m_pIUnkOuter, riid, ppv);
    }

    /* Validate and retrieve requested interface */
    if ( IsEqualUGUID(riid, &IID_IEcoHeapSort) ) {
        *ppv = &pCMe->m_pVTblIEcoHeapSort;
        pCMe->m_pVTblIEcoHeapSort->AddRef((IEcoHeapSort*)pCMe);
    }
	
    else if ( IsEqualUGUID(riid, &IID_IEcoUnknown) ) {
        *ppv = &pCMe->m_pVTblIEcoHeapSort;
        pCMe->m_pVTblIEcoHeapSort->AddRef((IEcoHeapSort*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoSortAndSearch) ) {
        *ppv = &pCMe->m_pVTblIEcoSortAndSearch;
        pCMe->m_pVTblIEcoHeapSort->AddRef((IEcoHeapSort*)pCMe);
    }
    else if ( IsEqualUGUID(riid, &IID_IEcoConnectionPointContainer) ) {
        *ppv = &pCMe->m_pVTblICPC;
        pCMe->m_pVTblIEcoHeapSort->AddRef((IEcoHeapSort*)pCMe);
    }
    else {
        *ppv = 0;
        return ERR_ECO_NOINTERFACE;
    }
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <summary>
 *   AddRef Function
 * </summary>
 *
 * <description>
 *   AddRef function for the IEcoHeapSort interface
 * </description>
 *
 */
static uint32_t ECOCALLMETHOD CEcoHeapSort_D8D41318_AddRef(/* in */ IEcoHeapSortPtr_t me) {
    CEcoHeapSort_D8D41318* pCMe = (CEcoHeapSort_D8D41318*)me;

    /* Pointer Validation */
    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    if (pCMe->m_pIUnkOuter != 0) {
        return pCMe->m_pIUnkOuter->pVTbl->AddRef(pCMe->m_pIUnkOuter);
    }
    return ++pCMe->m_cRef;
}

/*
 *
 * <summary>
 *   Release Function
 * </summary>
 *
 * <description>
 *   Release function for the IEcoHeapSort interface
 * </description>
 *
 */
static uint32_t ECOCALLMETHOD CEcoHeapSort_D8D41318_Release(/* in */ IEcoHeapSortPtr_t me) {
    CEcoHeapSort_D8D41318* pCMe = (CEcoHeapSort_D8D41318*)me;

    /* Pointer Validation */
    if (me == 0 ) {
        return -1; /* ERR_ECO_POINTER */
    }

    if (pCMe->m_pIUnkOuter != 0) {
        return pCMe->m_pIUnkOuter->pVTbl->Release(pCMe->m_pIUnkOuter);
    }

    /* Decrementing the component's reference count */
    --pCMe->m_cRef;
    /* If the count is zero, free the instance data */
    if ( pCMe->m_cRef == 0 ) {
        pCMe->Delete(pCMe);
		
        return 0;
    }
    return pCMe->m_cRef;
}

/* Recover the containing object from the secondary interface's actual offset. */
static CEcoHeapSort_D8D41318* CEcoHeapSort_FromSort(IEcoSortAndSearchPtr_t me) {
    if (me == 0) {
        return 0;
    }
    return (CEcoHeapSort_D8D41318*)((unsigned char*)me -
        offsetof(CEcoHeapSort_D8D41318, m_pVTblIEcoSortAndSearch));
}

static int16_t ECOCALLMETHOD CEcoHeapSort_SortQueryInterface(
    IEcoSortAndSearchPtr_t me, const UGUID* riid, void** ppv) {
    return CEcoHeapSort_D8D41318_QueryInterface(
        (IEcoHeapSort*)CEcoHeapSort_FromSort(me), riid, ppv);
}

static uint32_t ECOCALLMETHOD CEcoHeapSort_SortAddRef(IEcoSortAndSearchPtr_t me) {
    return CEcoHeapSort_D8D41318_AddRef((IEcoHeapSort*)CEcoHeapSort_FromSort(me));
}

static uint32_t ECOCALLMETHOD CEcoHeapSort_SortRelease(IEcoSortAndSearchPtr_t me) {
    return CEcoHeapSort_D8D41318_Release((IEcoHeapSort*)CEcoHeapSort_FromSort(me));
}

static CEcoHeapSort_D8D41318* CEcoHeapSort_FromCPC(IEcoConnectionPointContainer* me) {
    if (me == 0) return 0;
    return (CEcoHeapSort_D8D41318*)((unsigned char*)me -
        offsetof(CEcoHeapSort_D8D41318, m_pVTblICPC));
}

static int16_t ECOCALLMETHOD CEcoHeapSort_CPCQueryInterface(
    IEcoConnectionPointContainer* me, const UGUID* iid, void** out) {
    return CEcoHeapSort_D8D41318_QueryInterface(
        (IEcoHeapSort*)CEcoHeapSort_FromCPC(me), iid, out);
}
static uint32_t ECOCALLMETHOD CEcoHeapSort_CPCAddRef(IEcoConnectionPointContainer* me) {
    return CEcoHeapSort_D8D41318_AddRef((IEcoHeapSort*)CEcoHeapSort_FromCPC(me));
}
static uint32_t ECOCALLMETHOD CEcoHeapSort_CPCRelease(IEcoConnectionPointContainer* me) {
    return CEcoHeapSort_D8D41318_Release((IEcoHeapSort*)CEcoHeapSort_FromCPC(me));
}
static int16_t ECOCALLMETHOD CEcoHeapSort_EnumConnectionPoints(
    IEcoConnectionPointContainer* me, IEcoEnumConnectionPoints** out) {
    CEcoHeapSort_D8D41318* object = CEcoHeapSort_FromCPC(me);
    IEcoConnectionPoint* cp;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (object == 0) return ERR_ECO_POINTER;
    cp = (IEcoConnectionPoint*)object->m_pISinkCP;
    return createCEcoHeapSortEnumConnectionPoints(object->m_pIMem, &cp, 1, 0, out);
}
static int16_t ECOCALLMETHOD CEcoHeapSort_FindConnectionPoint(
    IEcoConnectionPointContainer* me, const UGUID* iid, IEcoConnectionPoint** out) {
    CEcoHeapSort_D8D41318* object = CEcoHeapSort_FromCPC(me);
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (object == 0 || iid == 0) return ERR_ECO_POINTER;
    if (!IsEqualUGUID(iid, &IID_IEcoHeapSortEvents)) return ERR_ECO_NOINTERFACE;
    *out = (IEcoConnectionPoint*)object->m_pISinkCP;
    (*out)->pVTbl->AddRef(*out);
    return ERR_ECO_SUCCESS;
}

/* All five Fire_On... helpers use the lecture 5 EnumConnections/Next/QI path.
 * Snapshot enumeration owns sink references; handler errors never stop traversal.
 * No sink implementation or element type is known inside the component. */
typedef enum HeapSortEvent { SortStarted, Compared, Swapped, HeapBuilt, SortFinished } HeapSortEvent;

static void CEcoHeapSort_Fire(CEcoHeapSort_D8D41318* me, HeapSortEvent event,
    const void* base, size_t count, size_t size, size_t left, size_t right, int result) {
    IEcoConnectionPoint* cp = (IEcoConnectionPoint*)me->m_pISinkCP;
    IEcoEnumConnections* enumerator = 0;
    IEcoHeapSortEvents* sink = 0;
    EcoConnectionData cd;
    IEcoUnknown* source = me->m_pIUnkOuter != 0 ? me->m_pIUnkOuter :
        (IEcoUnknown*)&me->m_pVTblIEcoHeapSort;
    if (CEcoHeapSortConnectionPoint_Count(me->m_pISinkCP) == 0) return;
    if (cp->pVTbl->EnumConnections(cp, &enumerator) != 0) return;
    while (enumerator->pVTbl->Next(enumerator, 1, &cd, 0) == 0) {
        if (cd.pUnk->pVTbl->QueryInterface(cd.pUnk, &IID_IEcoHeapSortEvents,
            (void**)&sink) == 0) {
            switch (event) {
                case SortStarted: sink->pVTbl->OnSortStarted(sink, source, base, count, size); break;
                case Compared: sink->pVTbl->OnCompare(sink, source, left, right, result); break;
                case Swapped: sink->pVTbl->OnSortSwap(sink, source, base, count, size, left, right); break;
                case HeapBuilt: sink->pVTbl->OnHeapBuilt(sink, source, base, count, size); break;
                case SortFinished: sink->pVTbl->OnSortFinished(sink, source, base, count, size); break;
            }
            sink->pVTbl->Release(sink);
        }
        cd.pUnk->pVTbl->Release(cd.pUnk);
    }
    enumerator->pVTbl->Release(enumerator);
}
static void Fire_OnSortStarted(CEcoHeapSort_D8D41318* me, const void* base, size_t count, size_t size) {
    CEcoHeapSort_Fire(me, SortStarted, base, count, size, 0, 0, 0);
}
static void Fire_OnCompare(CEcoHeapSort_D8D41318* me, size_t left, size_t right, int result) {
    CEcoHeapSort_Fire(me, Compared, 0, 0, 0, left, right, result);
}
static void Fire_OnSortSwap(CEcoHeapSort_D8D41318* me, const void* base,
    size_t count, size_t size, size_t left, size_t right) {
    CEcoHeapSort_Fire(me, Swapped, base, count, size, left, right, 0);
}
static void Fire_OnHeapBuilt(CEcoHeapSort_D8D41318* me, const void* base, size_t count, size_t size) {
    CEcoHeapSort_Fire(me, HeapBuilt, base, count, size, 0, 0, 0);
}
static void Fire_OnSortFinished(CEcoHeapSort_D8D41318* me, const void* base, size_t count, size_t size) {
    CEcoHeapSort_Fire(me, SortFinished, base, count, size, 0, 0, 0);
}

static void CEcoHeapSort_Swap(CEcoHeapSort_D8D41318* me, unsigned char* base,
                            size_t count, size_t size, size_t a, size_t b) {
    unsigned char* left = base + a * size;
    unsigned char* right = base + b * size;
    size_t index;
    unsigned char byte;
    for (index = 0; index < size; ++index) {
        byte = left[index];
        left[index] = right[index];
        right[index] = byte;
    }
    Fire_OnSortSwap(me, base, count, size, a, b);
}

/* Only internal nodes have children. Testing root < count/2 BEFORE multiplying
 * guarantees that 2*root+1 and the possible right child fit size_t. */
static void CEcoHeapSort_SiftDown(CEcoHeapSort_D8D41318* me,
                                unsigned char* base, size_t total, size_t count,
                                size_t root, size_t size, EcoSortCompare_t compare) {
    size_t child;
    int result;
    while (root < count / 2) {
        child = root * 2 + 1;
        if (child + 1 < count) {
            result = compare(base + child * size, base + (child + 1) * size);
            Fire_OnCompare(me, child, child + 1, result);
            if (result < 0) ++child;
        }
        result = compare(base + root * size, base + child * size);
        Fire_OnCompare(me, root, child, result);
        if (result >= 0) {
            break;
        }
        CEcoHeapSort_Swap(me, base, total, size, root, child);
        root = child;
    }
}

static void ECOCALLMETHOD CEcoHeapSort_Sort(IEcoSortAndSearchPtr_t me, void* base,
                                         size_t count, size_t size,
                                         EcoSortCompare_t compare) {
    unsigned char* bytes = (unsigned char*)base;
    size_t root;
    size_t end;
    CEcoHeapSort_D8D41318* object = CEcoHeapSort_FromSort(me);

    /* No array access or callback for zero/one element, even with null arguments. */
    if (count < 2) {
        return;
    }
    if (me == 0 || base == 0 || compare == 0 || size == 0 ||
        count > (size_t)-1 / size) {
        return;
    }

    Fire_OnSortStarted(object, base, count, size);
    /* Bottom-up construction of the maximum heap takes O(count) comparisons. */
    root = count / 2;
    while (root != 0) {
        --root;
        CEcoHeapSort_SiftDown(object, bytes, count, count, root, size, compare);
    }
    Fire_OnHeapBuilt(object, base, count, size);

    /* Move each maximum to the sorted suffix, then restore the smaller heap.
     * O(count*log(count)) comparisons; one byte and fixed indices of storage. */
    end = count;
    while (end > 1) {
        --end;
        CEcoHeapSort_Swap(object, bytes, count, size, 0, end);
        CEcoHeapSort_SiftDown(object, bytes, count, end, 0, size, compare);
    }
    Fire_OnSortFinished(object, base, count, size);
}

/*
 *
 * <summary>
 *   MyFunction Function
 * </summary>
 *
 * <description>
 *   Function
 * </description>
 *
 */
static int16_t ECOCALLMETHOD CEcoHeapSort_D8D41318_MyFunction(/* in */ IEcoHeapSortPtr_t me, /* in */ char_t* Name, /* out */ char_t** copyName) {
    CEcoHeapSort_D8D41318* pCMe = (CEcoHeapSort_D8D41318*)me;
    size_t index = 0;
    char_t* newName = 0;

    /* Pointer Validation */
    if (me == 0 || Name == 0 || copyName == 0) {
        return ERR_ECO_POINTER;
    }

    *copyName = 0;
    while (Name[index] != 0) {
        /* Eco allocator accepts a 32-bit size, including the terminator. */
        if (index == (size_t)((uint32_t)-1) - 1) {
            return ERR_ECO_INVALIDARG;
        }
        ++index;
    }
    newName = (char_t*)pCMe->m_pIMem->pVTbl->Alloc(pCMe->m_pIMem, (uint32_t)(index + 1));
    if (newName == 0) {
        return ERR_ECO_OUTOFMEMORY;
    }
    index = 0;
    while (Name[index] != 0) {
        newName[index] = Name[index];
        ++index;
    }
    newName[index] = 0;
    /* Copy first: Name may point to the previous component-owned copy. */
    if (pCMe->m_Name != 0) {
        pCMe->m_pIMem->pVTbl->Free(pCMe->m_pIMem, pCMe->m_Name);
    }
    pCMe->m_Name = newName;
    *copyName = newName;

    return ERR_ECO_SUCCESS;
}




/*
 *
 * <summary>
 *   Init Function
 * </summary>
 *
 * <description>
 *   Instance initialization function
 * </description>
 *
 */
static int16_t ECOCALLMETHOD initCEcoHeapSort_D8D41318(/*in*/ CEcoHeapSort_D8D41318Ptr_t me, /* in */ IEcoUnknownPtr_t pIUnkSystem) {
    CEcoHeapSort_D8D41318* pCMe = (CEcoHeapSort_D8D41318*)me;
    IEcoInterfaceBus1* pIBus = 0;

    IEcoInterfaceBus1MemExt* pIMemExt = 0;
    int16_t result = ERR_ECO_POINTER;
    UGUID* rcid = (UGUID*)&CID_EcoMemoryManager1;	

    /* Pointer Validation */
    if (me == 0 || pIUnkSystem == 0) {
        return result;
    }

    /* Storing the pointer to the system interface */
    result = pIUnkSystem->pVTbl->QueryInterface(pIUnkSystem, &GID_IEcoSystem, (void**)&pCMe->m_pISys);
    if (result != 0 || pCMe->m_pISys == 0) {
        return ERR_ECO_NOSYSTEM;
    }

    /* Getting the interface for working with the interface bus */
    result = pCMe->m_pISys->pVTbl->QueryInterface(pCMe->m_pISys, &IID_IEcoInterfaceBus1, (void **)&pIBus);
    if (result != 0 || pIBus == 0) {
        return ERR_ECO_NOBUS;
    }

    /* Getting the component ID for working with memory */
    result = pIBus->pVTbl->QueryInterface(pIBus, &IID_IEcoInterfaceBus1MemExt, (void**)&pIMemExt);
    if (result == 0 && pIMemExt != 0) {
        rcid = (UGUID*)pIMemExt->pVTbl->get_Manager(pIMemExt);
        pIMemExt->pVTbl->Release(pIMemExt);
    }

    /* Getting the memory allocator interface */
    result = pIBus->pVTbl->QueryComponent(pIBus, rcid, 0, &IID_IEcoMemoryAllocator1, (void**) &pCMe->m_pIMem);
    /* Check */
    if (result != 0 || pCMe->m_pIMem == 0) {
        result = ERR_ECO_GET_MEMORY_ALLOCATOR;
    }
    else {
        /* Dependencies belong to Init, in the existing Alloc -> object Init lifecycle.
         * CP construction rolls back all of its resources on failure. */
        result = createCEcoHeapSortConnectionPoint(pCMe->m_pIMem, pIBus,
            (IEcoConnectionPointContainer*)&pCMe->m_pVTblICPC,
            &IID_IEcoHeapSortEvents, &pCMe->m_pISinkCP);
    }

    /* Freeing */
    pIBus->pVTbl->Release(pIBus);

    return result;
}

/*
 *
 * <summary>
 *   Create Function
 * </summary>
 *
 * <description>
 *   Instance creation function
 * </description>
 *
 */
static int16_t ECOCALLMETHOD createCEcoHeapSort_D8D41318(/* in */ CEcoHeapSort_D8D41318Ptr_t pCMe, /* in */ IEcoUnknownPtr_t pIUnkSystem, /* in */ IEcoUnknownPtr_t pIUnkOuter) {
    int16_t result = ERR_ECO_POINTER;

    /* Pointer Validation */
    if (pCMe == 0) {
        return result; /* ERR_ECO_POINTER */
    }



    /* Borrowed: retaining the controller would create a reference cycle. */
    pCMe->m_pIUnkOuter = pIUnkOuter;
    return ERR_ECO_SUCCESS;
}

/*
 *
 * <summary>
 *   Delete Function
 * </summary>
 *
 * <description>
 *   Instance freeing function
 * </description>
 *
 */
static void ECOCALLMETHOD deleteCEcoHeapSort_D8D41318(/* in */ CEcoHeapSort_D8D41318Ptr_t pCMe) {
    IEcoMemoryAllocator1* pIMem = 0;

    if (pCMe != 0 ) {
        pIMem = pCMe->m_pIMem;
        deleteCEcoHeapSortConnectionPoint(pCMe->m_pISinkCP);
        /* Freeing */
        if ( pCMe->m_Name != 0 ) {
            pIMem->pVTbl->Free(pIMem, pCMe->m_Name);
        }
        if ( pCMe->m_pISys != 0 ) {
            pCMe->m_pISys->pVTbl->Release(pCMe->m_pISys);
        }
        pIMem->pVTbl->Free(pIMem, pCMe);
        pIMem->pVTbl->Release(pIMem);
    }
}

static CEcoHeapSort_D8D41318* FromUnknown(IEcoUnknown* me) {
    return (CEcoHeapSort_D8D41318*)((unsigned char*)me -
        offsetof(CEcoHeapSort_D8D41318, m_pVTblINondelegatingUnknown));
}

static uint32_t ECOCALLMETHOD InnerAddRef(IEcoUnknown* me) {
    if (me == 0) return (uint32_t)-1;
    return ++FromUnknown(me)->m_cRef;
}

static uint32_t ECOCALLMETHOD InnerRelease(IEcoUnknown* me) {
    CEcoHeapSort_D8D41318* object;
    if (me == 0) return (uint32_t)-1;
    object = FromUnknown(me);
    if (--object->m_cRef == 0) {
        object->Delete(object);
        return 0;
    }
    return object->m_cRef;
}

static int16_t ECOCALLMETHOD InnerQuery(IEcoUnknown* me, const UGUID* iid, void** out) {
    CEcoHeapSort_D8D41318* object;
    if (out == 0) return ERR_ECO_POINTER;
    *out = 0;
    if (me == 0 || iid == 0) return ERR_ECO_POINTER;
    object = FromUnknown(me);
    if (IsEqualUGUID(iid, &IID_IEcoUnknown)) {
        *out = me;
        InnerAddRef(me);
        return ERR_ECO_SUCCESS;
    }
    if (IsEqualUGUID(iid, &IID_IEcoHeapSort)) {
        *out = &object->m_pVTblIEcoHeapSort;
        object->m_pVTblIEcoHeapSort->AddRef((IEcoHeapSort*)*out);
    }
    else if (IsEqualUGUID(iid, &IID_IEcoSortAndSearch)) {
        *out = &object->m_pVTblIEcoSortAndSearch;
        object->m_pVTblIEcoSortAndSearch->AddRef((IEcoSortAndSearch*)*out);
    }
    else if (IsEqualUGUID(iid, &IID_IEcoConnectionPointContainer)) {
        *out = &object->m_pVTblICPC;
        object->m_pVTblICPC->AddRef((IEcoConnectionPointContainer*)*out);
    }
    else return ERR_ECO_NOINTERFACE;
    /* Public references belong to the controller, private references to Lab1. */
    return ERR_ECO_SUCCESS;
}

IEcoUnknownVTbl g_CEcoHeapSort_NondelegatingVTbl = {
    InnerQuery, InnerAddRef, InnerRelease
};

/* IEcoHeapSort Virtual Table */
IEcoHeapSortVTbl g_x2245125DB01140359FCA43A4406E50B5VTbl_D8D41318 = {
    CEcoHeapSort_D8D41318_QueryInterface,
    CEcoHeapSort_D8D41318_AddRef,
    CEcoHeapSort_D8D41318_Release,
    CEcoHeapSort_D8D41318_MyFunction
};

IEcoSortAndSearchVTbl g_IEcoSortAndSearchVTbl_D8D41318 = {
    CEcoHeapSort_SortQueryInterface,
    CEcoHeapSort_SortAddRef,
    CEcoHeapSort_SortRelease,
    CEcoHeapSort_Sort
};

static IEcoConnectionPointContainerVTbl g_CEcoHeapSort_CPCVTbl = {
    CEcoHeapSort_CPCQueryInterface, CEcoHeapSort_CPCAddRef, CEcoHeapSort_CPCRelease,
    CEcoHeapSort_EnumConnectionPoints, CEcoHeapSort_FindConnectionPoint
};



/* Object Instance */
CEcoHeapSort_D8D41318 g_xCEcoHeapSort_D8D41318 = {
    &g_x2245125DB01140359FCA43A4406E50B5VTbl_D8D41318,
    &g_IEcoSortAndSearchVTbl_D8D41318,
   
    initCEcoHeapSort_D8D41318,
    createCEcoHeapSort_D8D41318,
    deleteCEcoHeapSort_D8D41318,
    1, /* m_cRef */
    0, /* m_pIMem */
    0, /* m_pISys */
    0, /* m_Name */
    &g_CEcoHeapSort_NondelegatingVTbl,
    0, /* m_pIUnkOuter */
    &g_CEcoHeapSort_CPCVTbl,
    0  /* m_pISinkCP: one parent-owned point per instance */
};
