#include "common.h"
/** Trail_Release @ 0x800D825C (GAME.OVL) [confirmed]
 * If the trail exists and flag 2 is not already set: sets flag 2 (fade: Trail_DrawAll shortens it by 1 point per
 * frame and fades the color until length is 0) and detaches the owner like Trail_Detach (owner+0x58=0, flag
 * 0x2000 cleared, +4=0) but WITHOUT clearing the flags, so the residual tail stays visible. Callers: Proj_Kill,
 * Proj_UpdateClass9, Trail_DrawAll, Weapon_ApplyAreaDamage.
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

void Trail_Release(void *arg0) {
    u16 temp_v1;
    void *temp_a1;
    void *temp_v1_2;

    if (arg0 != NULL) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x28);
        if (!(temp_v1 & 2)) {
            temp_a1 = M2C_FIELD(arg0, void **, 4);
            M2C_FIELD(arg0, u16 *, 0x28) = (u16) (temp_v1 | 2);
            if (temp_a1 != NULL) {
                M2C_FIELD(temp_a1, s32 *, 0x58) = 0;
                temp_v1_2 = M2C_FIELD(arg0, void **, 4);
                M2C_FIELD(temp_v1_2, u16 *, 8) = (u16) (M2C_FIELD(temp_v1_2, u16 *, 8) & 0xDFFF);
            }
            M2C_FIELD(arg0, void **, 4) = NULL;
        }
    }
}
