#include "common.h"
/** Proj_DestroyProxy @ 0x80075AEC (GAME.OVL) [confirmed]
 * Read: if the projectile in +0x54 is alive, Proj_Kill + Fx_SpawnExplosionAt(object,pos +0x14,-2), then
 * Obj_Destroy; called by Beam_CheckCollisions and Collision_UpdateAll.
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

M2C_UNK Fx_SpawnExplosionAt(void *, void *, M2C_UNK); /* extern */
M2C_UNK Obj_Destroy(void *);                        /* extern */
M2C_UNK Proj_Kill(u8 *);                            /* extern */

void Proj_DestroyProxy(void *arg0) {
    u8 *temp_a0;

    temp_a0 = M2C_FIELD(arg0, u8 **, 0x54);
    if (*temp_a0 != 0) {
        Proj_Kill(temp_a0);
        Fx_SpawnExplosionAt(arg0, arg0 + 0x14, -2);
    }
    Obj_Destroy(arg0);
}
