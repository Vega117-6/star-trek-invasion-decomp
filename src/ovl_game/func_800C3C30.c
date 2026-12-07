/** PauseMenu_OnAbortMission @ 0x800C3C30 (GAME.OVL) [confirmed]
 * Entry 'Abort Mission' (index 0x85) of the pause menu 0x80116e00: after PauseMenu_DrawYesNoConfirm sets
 * 0x8005bd10 = 0xe (or 0xf in versus, 0x8011daf6).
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
extern s16 D_80058DCE;
extern s16 D_80058E0C;
extern s32 D_8005BD10;
extern s16 D_8011DAF6;
extern s16 D_8011DAFA;

void PauseMenu_OnAbortMission(s32 arg0, s32 arg1) {
    if ((arg1 != 0) && (PauseMenu_DrawYesNoConfirm() != 0)) {
        D_80058E0C = 0;
        if (D_8011DAF6 != 0) {
            D_8005BD10 = 0xF;
            D_8011DAFA = 1;
            D_80058DCE = 1;
            return;
        }
        D_8005BD10 = 0xE;
    }
}
