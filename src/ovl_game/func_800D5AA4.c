#include "common.h"
/** BorgTube_ClearVisitedNodes @ 0x800D5AA4 (GAME.OVL) [confirmed]
 * Zeroes node+6 and node+0x16 for all nodes (count from 8005c9c2) and the two visit stacks g80117144+0xfc/+0x14c
 * (20 entries), zeroes the exit counter.
 */

extern u8 D_8005C9B0[];
extern u8 *D_80117144;
void BorgTube_ClearVisitedNodes(void *arg0, s32 *arg1) {
    s32 unused[2];
    s32 i;
    s32 off;
    u8 *node;
    u8 *p;
    node = (u8 *)D_8005C9B0 + *(s16 *)((u8 *)*(void **)arg0 + 0x160) * 0x64;
    i = 0;
    if (*(s16 *)(node + 0x12) > 0) {
        off = 0;
        do {
            *(s16 *)((u8 *)(off + (s32)*(u8 **)((u8 *)arg0 + 0xC)) + 6) = 0;
            *(s16 *)((u8 *)(off + (s32)*(u8 **)((u8 *)arg0 + 0xC)) + 0x16) = 0;
            i++;
            off += 0x1C;
        } while (i < *(s16 *)(node + 0x12));
    }    i = 0;
    do {
        ((s32 *)(D_80117144 + 0xFC))[i] = 0;
        ((s32 *)(D_80117144 + 0x14C))[i] = 0;
        i++;
    } while (i < 0x14);
    *arg1 = 0;
}
