/** Ship_StartWarpOut @ 0x8008AEA4 (GAME.OVL) [confirmed]
 * Read: speed ext+0x2c=max(param_2,0x32)<<8, +0x48=Ship_UpdateWarpOut, Snd_Play(0x72), ext+0x54=param_4; caller
 * Ai_OrderWarpOut.
 */
#include "common.h"

void Snd_Play(s32, s32);
extern void Ship_UpdateWarpOut();
typedef struct Child { u8 pad[0x12]; s16 state; } Child;
typedef struct Inner { u8 pad0[0x28]; s32 cur; s32 target; u8 pad1[0x1C]; Child *child; u8 pad2[4]; s32 flag; } Inner;
typedef struct Ship { Inner *inner; u8 pad4[0x44]; void (*update)(); Child *child; s32 saved; s32 field54; s32 field58; } Ship;

void Ship_StartWarpOut(Ship *ship, s32 speed, s32 arg, u32 flag) {
    Child *child;

    if (flag == 0xFFFFFFFF) {
        flag = 0;
    }
    if (speed < 0x32) {
        speed = 0x32;
    }
    ship->inner->target = speed << 8;
    ship->inner->cur = ship->inner->target;
    ship->field54 = 0;
    ship->field58 = arg;
    ship->update = Ship_UpdateWarpOut;
    ship->inner->flag = flag;
    ship->saved = (s32)ship->child;
    child = ship->inner->child;
    if (child != 0) {
        child->state = 1;
    }
    Snd_Play(0x72, 0xF);
}
