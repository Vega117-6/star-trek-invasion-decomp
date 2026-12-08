#include "common.h"
/** Ai_StartTimedTurn @ 0x800A7B80 (GAME.OVL) [confirmed]
 * Ai_ComputeBearing toward param_2: obj+0x54 = yaw*256/param_3, obj+0x58 = pitch*256/param_3, fractions
 * obj+0x5C/0x60 cleared, duration obj+0x64; installs Ai_UpdateTimedTurn.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void Ai_UpdateTimedTurn(void);
extern s32 D_8011B40C;
extern s32 D_8011B410;
void Ai_ComputeBearing(void *, void *, s32);

void Ai_StartTimedTurn(void *arg0, void *arg1, s32 arg2) {
    s32 pitch;

    FIELD(arg0, void *, 0x48) = Ai_UpdateTimedTurn;
    FIELD(arg0, s32, 0x64) = arg2;
    Ai_ComputeBearing(arg0, (u8 *)arg1 + 0x14, 0);
    FIELD(arg0, s32, 0x54) = (D_8011B40C << 8) / arg2;
    pitch = (D_8011B410 << 8) / arg2;
    FIELD(arg0, s32, 0x5C) = 0;
    FIELD(arg0, s32, 0x60) = 0;
    FIELD(arg0, s32, 0x58) = pitch;
}
