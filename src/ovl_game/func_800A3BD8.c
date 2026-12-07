/** Script_Cmd_UnlockBonus @ 0x800A3BD8 (GAME.OVL) [confirmed]
 * Cmd 89, 1 arg: a0=0 -> 0x8005bd60=1, otherwise 0x8005bd62=1; Campaign_ApplyUnlocks/Game_ResetGlobals copy
 * them. 3 uses in MISS5 (a0: 0 x2, 1 x1).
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

extern s16 D_8005BD60;
extern s16 D_8005BD62;

s32 Script_Cmd_UnlockBonus(s32 arg0, s32 *arg1) {
    if (*arg1 == 0) {
        D_8005BD60 = 1;
    } else {
        D_8005BD62 = 1;
    }
    return 1;
}
