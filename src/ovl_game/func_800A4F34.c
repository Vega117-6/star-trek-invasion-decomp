/** Script_Cmd_StoreLockModeSetting @ 0x800A4F34 (GAME.OVL) [confirmed]
 * 0 args: global[6] = (0x8005bd54 != 0). 0x8005bd54 is the settings option (default 2, menu +6) that enables
 * lock mode in Player_UpdateTargeting 0x80076b7c; MISS1A MAIN tests global[6] to call ON_MOTION_LOCK. 1 use.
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

extern s16 D_8005BD54;
extern void *D_8011C294;

s32 Script_Cmd_StoreLockModeSetting(void) {
    if (D_8005BD54 != 0) {
        M2C_FIELD(D_8011C294, s32 *, 0x4C) = 1;
    } else {
        M2C_FIELD(D_8011C294, s32 *, 0x4C) = 0;
    }
    return 1;
}
