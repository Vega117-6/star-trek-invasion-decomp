/** PauseMenu_DrawBackground @ 0x800C3F34 (GAME.OVL) [confirmed]
 * Read in part: SetDefDrawEnv/SetDrawEnv, animated gradient grid (0x8011D8F8) with Gfx_DrawLineG2/RectF4 and a
 * frame with Gfx_DrawSpriteFT4; called by Game_PauseMenu.
 */
#include "common.h"

typedef struct ViewDef {
    u16 w;
    s16 ox;
    u16 h;
    s16 oy;
    u8 pad[8];
} ViewDef;

typedef struct ViewTable {
    ViewDef views[16];
    u8 *cur; /* 0x100: current draw buffer */
} ViewTable;

typedef struct Point16 {
    s16 x;
    s16 y;
} Point16;

extern void AddPrim(s32, void *);
extern void Gfx_DrawLineG2(Point16 *, Point16 *, s32, s32, s32, s32);
extern void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
extern void Gfx_DrawSpriteFT4(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void SetDefDrawEnv(void *, s16, s32, s32, s32);
extern void SetDrawEnv(void *, void *);
extern s32 D_800569B0;
extern u8 *D_80056B18;
extern s32 D_80056B1C;
extern u16 D_8005C36C;
extern s16 D_8005C36A[];
extern u8 *D_8005C468[];
extern s16 D_8005C48A;
extern s32 D_80116E44;
extern s32 D_80116E48;
extern s16 D_8011D8E6;
extern s16 D_8011D8F8[];

void PauseMenu_DrawBackground(s32 arg0, s32 width, s32 height) {
    Point16 p0;
    Point16 p1;
    u8 *prim;
    s32 bufY;
    s32 i; s32 j;
    s32 y;
    s32 x;
    s16 stepY;
    s16 ox;
    s16 centerY;
    s16 stepX;
    s32 dist;
    s32 color;
    s32 b, g, r; s32 cb, cg, cr;
    s32 cy, top, bottom, left, right, rx;
    s32 k; s32 h;
    s32 top2, top3, top4, bottom3, bottom4;

    centerY = ((s16)D_8005C36C >> 1) - (D_8005C48A >> 1);
    stepY = height / 7;
    prim = D_80056B18;
    stepX = width / 7;
    ox = D_8005C36A[0];
    bufY = (D_8005C468[0] != ((u8 *)D_8005C36A + 14)) << 8;
    SetDefDrawEnv(prim, 0x100 - width / 2, bufY + arg0, width + 1, height + 1 + ((u32)height >> 31 >> 1) + ((u32)height >> 30 >> 2) + ((u32)height >> 29 >> 3) + ((u32)height >> 28 >> 4) + ((u32)height >> 27 >> 5));
    prim[0x16] = D_800569B0;
    SetDrawEnv(prim + 0x1C, prim);
    AddPrim(D_80056B1C + 0x2C, prim + 0x1C);
    prim += 0x5C;
    D_80056B18 = prim;

    bufY = 0;
    for (i = 0; i < 8; i++) {
        p0.y = bufY;
        p1.y = bufY;
        p0.x = D_8011D8F8[0];
        p1.x = D_8011D8F8[0] + 100;
        Gfx_DrawLineG2(&p0, &p1, 0xF3E4CA, 0x830803, 10, 0);
        if (p1.x < width) {
            p0.x = p1.x;
            p1.x = width;
            Gfx_DrawLineG2(&p0, &p1, 0x830803, 0x830803, 10, 0);
        }
        if (D_8011D8F8[0] > 0) {
            p0.x = D_8011D8F8[0] - 100;
            p1.x = D_8011D8F8[0];
            Gfx_DrawLineG2(&p0, &p1, 0x8D1506, 0xF3E4CA, 10, 0);
        }
        if (p0.x > 0) {
            p1.x = p0.x;
            p0.x = 0;
            Gfx_DrawLineG2(&p0, &p1, 0x8D1506, 0x8D1506, 10, 0);
        }
        do { do { do { do { do { do { do { do { do { do { do { do { bufY += stepY; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    }

    x = 0;
    for (i = 0; i < 8; i++) {
        dist = x - D_8011D8F8[0];
        if (dist < 0) {
            dist = D_8011D8F8[0] - x;
        }
        if (dist > 100) {
            if (x < D_8011D8F8[0]) {
                color = 0x8D1506;
            } else {
                color = 0x830803;
            }
        } else {
            if (x < D_8011D8F8[0]) {
                b = 6;
                g = 0x15;
                r = 0x8D;
            } else {
                b = 3;
                g = 8;
                r = 0x83;
            }
            cb = 0xCA;
            cg = 0xE4;
            cr = 0xF3;
            cb -= (cb - b) * dist / 100; cg -= (cg - g) * dist / 100; cr -= (cr - r) * dist / 100;
            color = cb + (cg << 8) + (cr << 16);
        }
        p1.y = height - 1;
        p0.x = x;
        p0.y = 0;
        p1.x = x;
        Gfx_DrawLineG2(&p0, &p1, color, color, 10, 0);
        x += stepX;
    }

    {
        s16 *pp = D_8011D8F8;
        *pp += 3;
        if (*pp > width + 100) {
            *pp -= width + 200;
        }
    }

    prim = D_80056B18;
    bufY = (D_8005C468[0] != ((u8 *)D_8005C468 - 0xF0)) << 8;
    SetDefDrawEnv(prim, 0, bufY, 0x1FF, bufY + 0x100);
    prim[0x16] = D_800569B0;
    SetDrawEnv(prim + 0x1C, prim);
    AddPrim(D_80056B1C + 0x24, prim + 0x1C);
    prim += 0x5C;
    D_80056B18 = prim;

    if (D_8011D8E6 == 0) {
        cy = centerY - 6;
        h = 0x55 + ((u32)cy >> 31 >> 1);
        bufY = cy - h;
        left = ox - 0xDC;
        Gfx_DrawSpriteFT4(0xE4, left, bufY, 100, 15, 0, 0, D_80116E44, 0, 0);
        right = ox + 0x78;
        Gfx_DrawSpriteFT4(0xE4, right, bufY, 100, 15, 1, 0, D_80116E44, 0, 0);
        bufY = cy + h;
        Gfx_DrawSpriteFT4(0xE4, left, bufY, 100, 15, 0, 1, D_80116E48, 0, 0);
        Gfx_DrawSpriteFT4(0xE4, right, bufY, 100, 15, 1, 1, D_80116E48, 0, 0);

        x = left;
        Gfx_DrawRectF4(x, bufY - 0xD, 0x41, 0x14, 0x499F, 0, *(s32 *)(D_8005C468[0] + 0x70));
        bottom = bufY;
        bufY = 0x6C4387;
        Gfx_DrawRectF4(x, bottom - 0x17, 0x41, 8, 0x2C80C1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x21, 0x41, 8, 0x7DACE4, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x27, 0x41, 4, 0x5DA6F6, 0, *(s32 *)(D_8005C468[0] + 0x70));
        top = cy - h;
        Gfx_DrawRectF4(x, top + 0xD, 0x41, 0x14, bufY, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top + 0x23, 0x41, 8, 0x9A7AC1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top + 0x2D, 0x41, 8, 0xD39EEE, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top + 0x37, 0x41, 0x10, 0x5DA6F6, 0, *(s32 *)(D_8005C468[0] + 0x70));
        top2 = top + ((u32)top >> 31 >> 1);
        x = ox + 0x9C;
        Gfx_DrawRectF4(x, top2 + 0xD, 0x40, 0x14, bufY, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top2 + 0x23, 0x40, 8, 0x9A7AC1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top2 + 0x2D, 0x40, 8, 0xD39EEE, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, top2 + 0x37, 0x40, 0x10, 0x5DA6F6, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0xD, 0x40, 0x10, 0x499F, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x20, 0x40, 4, 0x2C80C1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x1D, 0x40, 0xE, 0x2C80C1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x13, 0x40, 4, 0x2C80C1, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom - 0x32, 0x40, 0x10, 0x5DA6F6, 0, *(s32 *)(D_8005C468[0] + 0x70));
        top3 = top2 + ((u32)top2 >> 31 >> 1);
        bottom3 = bottom + ((u32)bottom >> 31 >> 1);
        x = ox - 0x78;
        Gfx_DrawRectF4(x, top3 + 1, 0x37, 5, bufY, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom3 + 0xA, 0x37, 5, 0x499F, 0, *(s32 *)(D_8005C468[0] + 0x70));
        top4 = top3 + ((u32)bottom3 >> 30 >> 2);
        bottom4 = bottom3 + ((u32)bottom3 >> 31 >> 1);
        x = ox + 0x41;
        Gfx_DrawRectF4(x, top4 + 1, 0x37, 5, bufY, 0, *(s32 *)(D_8005C468[0] + 0x70));
        Gfx_DrawRectF4(x, bottom4 + 0xA, 0x37, 5, 0x499F, 0, *(s32 *)(D_8005C468[0] + 0x70));
    }
}
