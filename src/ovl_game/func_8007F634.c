/** Ai_StartRollMatch @ 0x8007F634 (GAME.OVL) [confirmed]
 * If not already active (obj+0x100&0x80): ext+0x138 = angle from Ai_GetRollMatchAngle; if |angle|>0x31 sets
 * 0x80, ext+0x140 = reference ship, clears ext+0xD9/0x13A/0x13C. Called by Ai_UpdateCombat 800BDFD4 (the fighter
 * rolls to align with the target) and by Ai_CheckRollTarget.
 */
#include "common.h"

s16 Ai_GetRollMatchAngle(void *obj, s32 arg1, s32 flag);

void Ai_StartRollMatch(void *arg0, s32 arg1) {
    s32 angle;

    if (*(s32 *)((u8 *)arg0 + 0x100) & 0x80) {
        return;
    }
    *(s16 *)(*(u8 **)arg0 + 0x138) = Ai_GetRollMatchAngle(arg0, arg1, 1);
    angle = *(s16 *)(*(u8 **)arg0 + 0x138);
    if (angle < 0) {
        angle = -angle;
    }
    if (angle < 0x32) {
        return;
    }
    *(s32 *)((u8 *)arg0 + 0x100) |= 0x80;
    *(s32 *)(*(u8 **)arg0 + 0x140) = arg1;
    *(u8 *)(*(u8 **)arg0 + 0xD9) = 0;
    *(s16 *)(*(u8 **)arg0 + 0x13A) = 0;
    *(s16 *)(*(u8 **)arg0 + 0x13C) = 0;
}
