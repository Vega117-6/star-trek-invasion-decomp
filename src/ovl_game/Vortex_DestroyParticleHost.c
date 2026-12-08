#include "common.h"
/** Vortex_DestroyParticleHost @ 0x800FC42C (GAME.OVL) [confirmed]
 * Installed by Vortex_AttachParticles in the object's +0x4C: frees the slot (owner +8 = 0 of the slot pointed to
 * by +0x9C) and calls Obj_Destroy; no direct caller.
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

M2C_UNK Obj_Destroy();                              /* extern */

void Vortex_DestroyParticleHost(void *arg0) {
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg0, void **, 0x9C);
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 8) = 0;
    }
    Obj_Destroy();
}
