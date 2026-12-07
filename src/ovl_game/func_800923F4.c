/** Fx_DestroyShockwave @ 0x800923F4 (GAME.OVL) [confirmed]
 * Verified: frees +0x58 (pool of 440 particles) and +0x5C (Color fade of 0x18 bytes) with Mem_Free, then
 * Obj_Destroy; installed in +0x4C by Fx_StartShockwave.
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

void Fx_DestroyShockwave(void *arg0) {
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x58));
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x5C));
    Obj_Destroy(arg0);
}
