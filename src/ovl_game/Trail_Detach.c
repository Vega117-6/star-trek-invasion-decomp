#include "common.h"
/** Trail_Detach @ 0x800D8218 (GAME.OVL) [confirmed]
 * If the owner (+4) exists, zeroes owner+0x58 (trail pointer) and clears flag 0x2000 from owner+8; then +4=0 and
 * flag +0x28=0 (trail vanishes immediately). Callers: Trail_DrawAll, Trail_Spawn,
 * Weapon_FireChargedPhotonicMissile.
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

void Trail_Detach(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    if (arg0 != NULL) {
        temp_v0 = M2C_FIELD(arg0, void **, 4);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_v0, s32 *, 0x58) = 0;
            temp_v1 = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(temp_v1, u16 *, 8) = (u16) (M2C_FIELD(temp_v1, u16 *, 8) & 0xDFFF);
        }
        M2C_FIELD(arg0, void **, 4) = NULL;
        M2C_FIELD(arg0, s16 *, 0x28) = 0;
    }
}
