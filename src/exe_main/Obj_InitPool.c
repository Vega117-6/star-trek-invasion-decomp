#include "common.h"
/** Obj_InitPool @ 0x800300C8 (SLUS_009.24) [confirmed]
 * Links the pool at 0x8005FAA8 into the free list with stride 0x16C up to 0x80065CC4 (69 slots) and zeroes the
 * 10 per-class lists at 0x80065F54.
 */

extern u8 D_8005FAA8[];extern s32 D_80065F54;extern s32 D_80065F58;extern void *D_80065F48;extern s32 D_80065F4C;extern s32 D_80065F50;extern s16 D_80065FA4;extern s16 D_80065FA6;extern s16 D_80065FA8;extern s16 D_80065FAA;
void Obj_InitPool(void) {
    u8 *prev; u8 *cur; u8 *end; s32 off;
    prev = NULL; off = 0;
    D_80065FA4 = 0; D_80065FA8 = 0; D_80065FA6 = 0; D_80065FAA = 0x46;
    do {
        *(s32 *)((u8 *)&D_80065F54 + off) = 0;
        *(s32 *)((u8 *)&D_80065F58 + off) = 0;
        off += 8;
    } while (off < 0x50);
    cur = D_8005FAA8;
    end = D_8005FAA8 + 0x621C;    for (; cur < end; ) {
        u8 *p = cur;
        *(u8 **)(p + 0x12C) = prev;
        *(s32 *)(p + 0x134) = 0;
        *(s32 *)(p + 0x138) = 0;
        p[0xC] = 0;
        prev = p;
        cur = p + 0x16C;
        *(u8 **)(p + 0x130) = cur;
    }    *(u8 **)(prev + 0x130) = NULL;
    D_80065F48 = D_8005FAA8; D_80065F4C = 0; D_80065F50 = 0;
}
