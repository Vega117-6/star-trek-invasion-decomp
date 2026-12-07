/** Fx_FreeWreckSeam @ 0x80086564 (GAME.OVL) [confirmed]
 * Verified: state=5 and Mem_Free of the three arrays of entry +0x4C (widths, n*2 bytes), +0x50 (colors, n*4),
 * +0x54 (fade factors, n*2); called only by Fx_ShutdownWreckSeams (Ship_UpdateBreakApartController frees the
 * same three areas inline)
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

M2C_UNK Mem_Free(s32);                              /* extern */

void Fx_FreeWreckSeam(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0) = 5;
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x4C));
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x50));
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x54));
}
