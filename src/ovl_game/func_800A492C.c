/** Script_Cmd_SetAiWeaponBias @ 0x800A492C (GAME.OVL) [confirmed]
 * Cmd: 0 args: 0x8011b434=1 (cleared by Mission_ResetState 0x80097200); Ai_ChooseWeaponIndex 0x800bf34c lines
 * 13-17: for ships with +0xfc&0x4000 it skips the random weapon choice about half the time. 3 uses (MISS4 Main,
 * MISS5A, MISS6).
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

extern s8 D_8011B434;

s32 Script_Cmd_SetAiWeaponBias(void) {
    D_8011B434 = 1;
    return 1;
}
