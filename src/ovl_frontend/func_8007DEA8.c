/** ScreenAdjust_HandleInput @ 0x8007DEA8 (FRONTEND.OVL) [confirmed]
 * With the arrows moves the display offset in DISPENV ctx+0x34/0x38 (limits x -0xC..0x1B, y 0..0x30) and moves
 * the arrows; sound 0xBB at the limit
 */
#include "common.h"

typedef struct Sprite {
    s32 pad0;
    s32 y;
    s32 pad8;
    s32 padC;
    s32 x;
    u8 pad14[8];
    s16 cy;
    s16 cx;
} Sprite;

typedef struct Link {
    u8 pad[0x18];
    struct Link2 *next;
} Link;

typedef struct Link2 {
    u8 pad[0x10];
    Sprite *sprite;
} Link2;

typedef struct Cursor {
    u8 pad0[8];
    s32 y;
    s32 x;
    s32 pad10;
    s32 pad14;
} Cursor;

void Snd_Play(s32, s32);

void ScreenAdjust_HandleInput(void *arg0, void *arg1, s32 buttons) {
    u8 *base;
    s32 *cur;
    Sprite *sp;
    s32 v;
    u16 t;

    base = *(u8 **)((u8 *)arg0 + 4);
    cur = *(s32 **)((u8 *)arg1 + 4);
    sp = (*(Link2 **)(*(u8 **)(base + 0x65C) + 0x18))->sprite;
    if (buttons & 0x10) {
        sp->x = (*(s16 *)(base + 0x656) - sp->cx) << 16;
        cur[3] -= cur[5]; v = cur[3];
        if (v < 0) {
            cur[3] = 0;
            Snd_Play(0xBB, 0xF);
        }
        t = *(u16 *)((u8 *)cur + 0xE);
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x34) + 0xA) = t;
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x38) + 0xA) = t;
    } else {
        sp->x = *(s16 *)(base + 0x656) << 16;
    }
    base = *(u8 **)((u8 *)arg0 + 4);
    sp = (*(Link2 **)(*(u8 **)(base + 0x67C) + 0x18))->sprite;
    if (buttons & 0x40) {
        sp->x = (*(s16 *)(base + 0x676) + sp->cx) << 16;
        cur[3] += cur[5]; v = cur[3];
        if (v > 0x300000) {
            cur[3] = 0x300000;
            Snd_Play(0xBB, 0xF);
        }
        t = *(u16 *)((u8 *)cur + 0xE);
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x34) + 0xA) = t;
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x38) + 0xA) = t;
    } else {
        sp->x = *(s16 *)(base + 0x676) << 16;
    }
    base = *(u8 **)((u8 *)arg0 + 4);
    sp = (*(Link2 **)(*(u8 **)(base + 0x66C) + 0x18))->sprite;
    if (buttons & 0x80) {
        sp->y = (*(s16 *)(base + 0x664) - sp->cy) << 16;
        cur[2] -= cur[4]; v = cur[2];
        if (v < -0xC0000) {
            cur[2] = -0xC0000;
            Snd_Play(0xBB, 0xF);
        }
        t = *(u16 *)((u8 *)cur + 0xA);
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x34) + 8) = t;
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x38) + 8) = t;
    } else {
        sp->y = *(s16 *)(base + 0x664) << 16;
    }
    base = *(u8 **)((u8 *)arg0 + 4);
    sp = (*(Link2 **)(*(u8 **)(base + 0x68C) + 0x18))->sprite;
    if (buttons & 0x20) {
        sp->y = (*(s16 *)(base + 0x684) + sp->cy) << 16;
        cur[2] += cur[4]; v = cur[2];
        if (v > 0x1B0000) {
            cur[2] = 0x1B0000;
            Snd_Play(0xBB, 0xF);
        }
        t = *(u16 *)((u8 *)cur + 0xA);
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x34) + 8) = t;
        *(u16 *)(*(u8 **)((u8 *)arg0 + 0x38) + 8) = t;
    } else {
        sp->y = *(s16 *)(base + 0x684) << 16;
    }
}
