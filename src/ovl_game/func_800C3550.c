/** PauseMenu_OnContinue @ 0x800C3550 (GAME.OVL) [confirmed]
 * Entry 'Continue' (index 0x21) of the pause menu 0x80116df0: zeroes 0x80058e0c and plays sound 10.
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

M2C_UNK Snd_Play(M2C_UNK, M2C_UNK);                 /* extern */
extern s16 D_80058E0C;
extern void *D_8011D8C0;

void PauseMenu_OnContinue(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (M2C_FIELD(D_8011D8C0, s32 *, 8) & 0x4000)) {
        D_80058E0C = 0;
        Snd_Play(0xA, 0xF);
    }
}
