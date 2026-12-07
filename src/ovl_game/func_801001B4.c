/** Boss_InitParts @ 0x801001B4 (GAME.OVL) [confirmed]
 * For k=0..5: part[table 8011A048[k]].flags ^= 3, part[table 8011A040[k]].flags |= 8 and +8 (life) = ship type
 * table 0x8011C2FC[model]*0x44+0x3C, +0xC = index; parts array obj+0x144.
 */
#include "common.h"

extern u8 D_8011A040[];
extern u8 D_8011A048[];
extern u8 *g_ShipTypes;

void Boss_InitParts(void *arg0) {
    u8 *dstIdx;
    u8 *srcIdx;
    u8 *shipBase;
    u16 count;
    u16 step;
    u16 prev;
    s32 *entB;

    dstIdx = D_8011A040;
    srcIdx = D_8011A048;
    count = 5;
    shipBase = g_ShipTypes;
    step = 0xFFFF;
    do {
        entB = (s32 *)(*(u8 **)((u8 *)arg0 + 0x144) + srcIdx[0] * 0x10);
        *entB ^= 3;
        entB = (s32 *)(*(u8 **)((u8 *)arg0 + 0x144) + dstIdx[0] * 0x10);
        *entB |= 8;
        dstIdx++;
        *(u16 *)((u8 *)entB + 8) = *(u16 *)(shipBase + *(s16 *)((u8 *)*(void **)arg0 + 0xC8) * 0x44 + 0x3C);
        *(s16 *)((u8 *)entB + 0xC) = srcIdx[0];
        srcIdx++;
        prev = count;
        count += step;
    } while (prev != 0);
}
