#include "common.h"
/** Lib_StartIntrVSync @ 0x80048C40 (SLUS_009.24) [confirmed]
 * Sets timer 1 (hretrace) to 0x100, zeroes the VBlank counter and the eight slots, registers Lib_DispatchVBlank
 * on IRQ 0 and returns Lib_SetVSyncCallbackSlot. Called by Lib_StartIntr.
 */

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
M2C_UNK Lib_IntrMemClear2(M2C_UNK *, M2C_UNK);      /* extern */
extern M2C_UNK D_80051140;
extern s32 D_80051160;
extern s32 *D_80051164;
extern M2C_UNK Lib_DispatchVBlank;
extern M2C_UNK Lib_SetVSyncCallbackSlot;

M2C_UNK *Lib_StartIntrVSync(void) {
    *D_80051164 = 0x100;
    D_80051160 = 0;
    Lib_IntrMemClear2(&D_80051140, 8);
    InterruptCallback(0, &Lib_DispatchVBlank);
    return &Lib_SetVSyncCallbackSlot;
}
