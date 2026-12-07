/** Debrief_DestroyRevealSprites @ 0x80084360 (FRONTEND.OVL) [confirmed]
 * Installed in obj+0x4C by handler 24 (0x800845C8) next to 0x80083F0C: Mem_Free of obj+0x9C and Obj_Destroy. In
 * Ghidra the function wrongly extends above the handler 0x8008439C.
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
M2C_UNK Obj_Destroy(void *);                        /* extern */

void Debrief_DestroyRevealSprites(void *arg0) {
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x9C));
    M2C_FIELD(arg0, s32 *, 0x9C) = 0;
    Obj_Destroy(arg0);
}
