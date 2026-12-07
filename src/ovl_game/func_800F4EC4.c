/** Reticle_UpdateTargetMarker @ 0x800F4EC4 (GAME.OVL) [confirmed]
 * Advances the angle +0x36 by +0x34 (&0xFFF), decrements the timers +0x30/+0x2C/+0x28 if >0, with +0x30<1 calls
 * Hud_DrawTargetHealthBars(0x808080) and saves the screen position (from 0x8011E3AC/3B0 or +0x24) in +0x80.
 */
#include "common.h"

extern void Hud_DrawTargetHealthBars(void *, s32, u16 *);
extern s16 D_80058DCC;
extern s32 D_8011E3AC;
extern u16 D_8011E3B0;
extern u16 D_8011E3B2;

typedef struct {
    u16 first;
    u16 second;
} MarkerPos;

void Reticle_UpdateTargetMarker(void *arg0) {
    MarkerPos pos;
    s32 idx;
    s32 hp;

    idx = D_80058DCC << 7;
    if (*(s32 *)((u8 *)&D_8011E3AC + idx) != 0) {
        pos.first = *(u16 *)((u8 *)&D_8011E3B0 + idx);
        pos.second = *(u16 *)((u8 *)&D_8011E3B2 + idx);
    } else {
        pos.first = *(u16 *)((u8 *)arg0 + 0x24);
        pos.second = *(u16 *)((u8 *)arg0 + 0x26);
    }
    hp = *(s32 *)((u8 *)arg0 + 0x30);
    *(u16 *)((u8 *)arg0 + 0x36) = (*(u16 *)((u8 *)arg0 + 0x36) + *(u16 *)((u8 *)arg0 + 0x34)) & 0xFFF;
    if (hp > 0) {
        *(s32 *)((u8 *)arg0 + 0x30) = hp - 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0x2C) > 0) {
        *(s32 *)((u8 *)arg0 + 0x2C) -= 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0x28) > 0) {
        *(s32 *)((u8 *)arg0 + 0x28) -= 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0x30) <= 0) {
        Hud_DrawTargetHealthBars(arg0, 0x808080, (u16 *)&pos);
    }
    *(MarkerPos *)((u8 *)arg0 + 0x80) = pos;
}
