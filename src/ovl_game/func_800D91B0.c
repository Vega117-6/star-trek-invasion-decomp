#include "common.h"
/** Flash_Spawn @ 0x800D91B0 (GAME.OVL) [confirmed]
 * Takes slot g8011881c (circular index %16, no free check) of pool g8011de6c: +0=1, +0x10 frame=0, +4 initial
 * scale=param_4, +8 final scale=param_5, +0x2c initial color=param_2, +0x30 final color=param_3, +0x1c..0x28
 * position (4 words copied from param_1). Only caller Proj_UpdateClass9 (type 0x10 with bit 8, every 3 frames)
 * with color 0xf0b060->0 and scale 10->0x9c4 (2500).
 */

extern s32 D_8011881C;
extern s32 D_8011DE6C;

typedef struct FlashPayload {
    s32 w[4];
} FlashPayload;

void Flash_Spawn(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 slot;
    s32 next;
    s32 wrapped;
    u8 *entry;

    slot = D_8011881C;
    next = slot + 1;
    wrapped = next;
    entry = (u8 *)(D_8011DE6C + slot * 0x38);
    if (next < 0) {
        wrapped = slot + 0x10;
    }
    D_8011881C = next - ((wrapped >> 4) * 0x10);
    *(FlashPayload *)(entry + 0x1C) = *(FlashPayload *)arg0;
    *(s32 *)(entry + 0) = 1;
    *(s32 *)(entry + 0x2C) = arg1;
    *(s32 *)(entry + 0x30) = arg2;
    *(s32 *)(entry + 4) = arg3;
    *(s32 *)(entry + 8) = arg4;
    *(s32 *)(entry + 0x10) = 0;
}
