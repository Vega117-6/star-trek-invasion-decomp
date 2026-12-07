/** Ai_UpdateMineLayer @ 0x800A7EA8 (GAME.OVL) [confirmed]
 * Per frame: if obj+0x5C <= 0, Weapon_DropMineBehind(ship, weapon 8011C308+0x374 = index 17, model obj+0x60,
 * duration obj+0x64), reloads obj+0x58, mines left obj+0x54--; closes (obj+0x4C) when the ship dies or the mines
 * run out.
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

M2C_UNK Weapon_DropMineBehind(void *, s32, s32, s32); /* extern */
extern s32 D_8011C308;

void Ai_UpdateMineLayer(void *arg0) {
    s32 temp_v0;
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0xD0);
    if ((M2C_FIELD(temp_a0, s8 *, 0xC) == 0) || (M2C_FIELD(arg0, s32 *, 0x54) <= 0)) {
        M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
        return;
    }
    if (!(M2C_FIELD(temp_a0, s32 *, 0xFC) & 0x10)) {
        temp_v0 = M2C_FIELD(arg0, s32 *, 0x5C) - 1;
        M2C_FIELD(arg0, s32 *, 0x5C) = temp_v0;
        if (temp_v0 <= 0) {
            Weapon_DropMineBehind(temp_a0, D_8011C308 + 0x374, M2C_FIELD(arg0, s32 *, 0x60), M2C_FIELD(arg0, s32 *, 0x64));
            M2C_FIELD(arg0, s32 *, 0x5C) = (s32) M2C_FIELD(arg0, s32 *, 0x58);
            M2C_FIELD(arg0, s32 *, 0x54) = (s32) (M2C_FIELD(arg0, s32 *, 0x54) - 1);
        }
    }
}
