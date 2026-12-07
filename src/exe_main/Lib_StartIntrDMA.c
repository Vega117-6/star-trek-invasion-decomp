/** Lib_StartIntrDMA @ 0x80048D60 (SLUS_009.24) [confirmed]
 * Read: DICR=0, InterruptCallback(3,...), returns the DMA handler; called by Lib_StartIntr.
 */
#include "common.h"

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK InterruptCallback(M2C_UNK, M2C_UNK *);      /* extern */
M2C_UNK Lib_IntrMemClear3(M2C_UNK *, M2C_UNK);      /* extern */
extern s32 *D_80051170;
extern M2C_UNK D_80051174;
extern M2C_UNK func_80048DAC;
extern M2C_UNK setIntrDMA;

M2C_UNK *Lib_StartIntrDMA(void) {
    Lib_IntrMemClear3(&D_80051174, 8);
    *D_80051170 = 0;
    InterruptCallback(3, &func_80048DAC);
    return &setIntrDMA;
}
