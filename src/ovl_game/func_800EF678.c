#include "common.h"
/** Hud_ResetWeaponListFade @ 0x800EF678 (GAME.OVL) [confirmed]
 * memset of 0x2D bytes at 8011E570 (15 RGB colors of the weapon list), 8011E56B=0, 8011E5E0=-1 and
 * 8011E64C=DAT_800569BC (reference frame); callers Hud_Init and Player_UpdateWeapons.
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

M2C_UNK memset_80042F00(M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
extern s32 g_FrameCounter;
extern s8 D_8011E56B;
extern M2C_UNK D_8011E570;
extern s32 D_8011E5E0;
extern s32 D_8011E64C;

void Hud_ResetWeaponListFade(void) {
    memset_80042F00(&D_8011E570, 0, 0x2D);
    D_8011E56B = 0;
    D_8011E5E0 = -1;
    D_8011E64C = g_FrameCounter;
}
