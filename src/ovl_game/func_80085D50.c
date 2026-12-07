/** Debris_DestroyChunk @ 0x80085D50 (GAME.OVL) [confirmed]
 * Verified: Mem_Free of +0x68 and +0x6C (lists of indices/flags of the break edges, length +0x64) if not null,
 * then Obj_Destroy; installed in +0x4C by Ship_BreakApart (800898a8 r.138) on the sections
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

void Debris_DestroyChunk(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;

    temp_a0 = M2C_FIELD(arg0, s32 *, 0x68);
    if (temp_a0 != 0) {
        Mem_Free(temp_a0);
    }
    temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x6C);
    if (temp_a0_2 != 0) {
        Mem_Free(temp_a0_2);
    }
    Obj_Destroy(arg0);
}
