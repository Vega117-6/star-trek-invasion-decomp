#include "common.h"
/** Mission_DestroyVortexObject @ 0x80090210 (GAME.OVL) [confirmed]
 * Destructor (+0x4c) installed by Mission_SpawnVortexObject: Mem_Free of the three rings +0x60/+0x64/+0x68, of
 * +0x8c (0x8004 buffer from resource 0x12f, type 0x10 only) if present, then Obj_Destroy.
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

M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */

void Mission_DestroyVortexObject(void *arg0) {
    s32 temp_a0;

    Mem_Free(M2C_FIELD(arg0, s32 *, 0x60));
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x64));
    Mem_Free(M2C_FIELD(arg0, s32 *, 0x68));
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x8C);
    if (temp_a0 != 0) {
        Mem_Free(temp_a0);
    }
    Obj_Destroy(arg0);
}
