#include "common.h"
/** Pad_SetRepeatA @ 0x80070010 (GAME.OVL) [confirmed]
 * Read: writes +0x20/+0x22 (repeat delays), clears counter +0x12 and bits +0x18/+0x1C; used by
 * Hud_DrawWeaponSelectList and Player_UpdateWeapons.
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

void Pad_SetRepeatA(void *arg0, s16 arg1, s16 arg2) {
    M2C_FIELD(arg0, s16 *, 0x20) = arg1;
    M2C_FIELD(arg0, s16 *, 0x22) = arg2;
    M2C_FIELD(arg0, s16 *, 0x12) = 0;
    M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
}
