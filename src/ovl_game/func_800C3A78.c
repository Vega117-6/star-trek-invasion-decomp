/** PauseMenu_OnRestartMission @ 0x800C3A78 (GAME.OVL) [confirmed]
 * Entry 'Restart Mission' (index 0x26) of the pause menu 0x80116df8: after PauseMenu_DrawYesNoConfirm sets
 * 0x8005bd10 = 8.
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

s32 PauseMenu_DrawYesNoConfirm();                   /* extern */
extern s16 D_80058E0C;
extern s32 D_8005BD10;

void PauseMenu_OnRestartMission(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (PauseMenu_DrawYesNoConfirm() != 0)) {
        D_8005BD10 = 8;
        D_80058E0C = 0;
    }
}
