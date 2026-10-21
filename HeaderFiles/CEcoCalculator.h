/* Private layout shared by the five independently built calculator providers.
 * Based on InsideACOM Lessons 02, 03, 05, 06, 07 (Vladimir Bashev, 2018).
 * ECO_CALCULATOR_KIND selects A=1, B=2, C=3, D=4, E=5 at build time.
 */
#ifndef C_ECO_CALCULATOR_H
#define C_ECO_CALCULATOR_H
#include "IEcoCalculatorX.h"
#include "IEcoCalculatorY.h"
#include "IEcoSystem1.h"
#include "IdEcoMemoryManager1.h"

typedef struct CEcoCalculator {
    IEcoCalculatorXVTbl* x;
    IEcoCalculatorYVTbl* y;
    IEcoUnknownVTbl* inner;
    uint32_t refs;
    IEcoMemoryAllocator1* memory;
    IEcoUnknown* controller; /* borrowed; B only */
    IEcoCalculatorX* containedX; /* D owns an independent object */
    IEcoUnknown* aggregatedB; /* E owns only B's private unknown */
} CEcoCalculator;
#endif
