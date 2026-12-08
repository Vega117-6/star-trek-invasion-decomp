#include "common.h"
/** Script_Cmd_HudBrightenIcons @ 0x800A37A0 (GAME.OVL) [hot]
 * Cmd 114: icon colour 0x8011E5F4 += 0x303030, flag 0x8011E56A = 0. Hud_Draw adds the 0x404040 overlay to the
 * icon in the one-player HUD and skips the conditional one in the two-player HUD. Tested in MISS1 for the
 * transition 0x923850->0xC26880 by invoking the command from the VM.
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

extern s8 D_8011E56A;
extern s32 D_8011E5F4;

s32 Script_Cmd_HudBrightenIcons(void) {
    D_8011E56A = 0;
    D_8011E5F4 += 0x303030;
    return 1;
}
