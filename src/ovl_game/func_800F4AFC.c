/** Reticle_ValidateTarget @ 0x800F4AFC (GAME.OVL) [confirmed]
 * Zeroes ctx+0 and, if target +0x18 has a dead slot (obj+0x0C==0), flag 0x10 in +0xFC or
 * Reticle_IsTargetVisible=0, calls Reticle_ReleaseTarget; cited as a reference in mod_chase_camera.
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

s32 Reticle_IsTargetVisible(void *, void *, s16, s16); /* extern */
M2C_UNK Reticle_ReleaseTarget(void *);              /* extern */

void Reticle_ValidateTarget(void *arg0) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0x18);
    M2C_FIELD(arg0, s32 *, 0) = 0;
    if ((temp_a0 != NULL) && ((M2C_FIELD(temp_a0, s8 *, 0xC) == 0) || (M2C_FIELD(temp_a0, s32 *, 0xFC) & 0x10) || (Reticle_IsTargetVisible(temp_a0, arg0 + 0x24, M2C_FIELD(arg0, s16 *, 0x20), M2C_FIELD(arg0, s16 *, 0x22)) == 0))) {
        Reticle_ReleaseTarget(arg0);
    }
}
