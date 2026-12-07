/** Databank_SetFade @ 0x8008F6C4 (FRONTEND.OVL) [confirmed]
 * Scales GTE lights, background color and CLUT 0x800AF678 (16 colors, loaded at 0x2C0,0x1FF) by factor
 * param_1/256
 */
#include "common.h"

void Light_InitDefaults(void);
void VectorNormal(s32 *src, s32 *dst);
void Light_SetDirection(s32 idx, s32 *dir);
void Light_SetColor(s32 idx, s32 r, s32 g, s32 b);
void SetBackColor(s32 r, s32 g, s32 b);
s32 LoadImage(s16 *rect, u16 *data);
s32 DrawSync(s32 mode);
extern s32 D_8009978C, D_80099790, D_80099794, D_8009979C, D_800997A0, D_800997A4;
extern u8 D_80099784, D_80099785, D_80099786, D_80099788, D_80099789, D_8009978A;
extern u16 D_800AF678[];
extern u16 D_800AF650[];

void Databank_SetFade(s32 fade) {
    s32 dir[3];
    s16 rect[4];
    u16 *src;
    u16 *dst;
    s32 i;
    s32 c;
    s32 ra, gb, bb;
    u16 v;
    u32 w;
    s32 p;
    s32 r, g, b;

    Light_InitDefaults();
    dir[0] = D_8009978C;
    dir[1] = D_80099790;
    dir[2] = D_80099794;
    VectorNormal(dir, dir);
    Light_SetDirection(0, dir);
    Light_SetColor(0, (D_80099784 * fade) >> 8, (D_80099785 * fade) >> 8, (D_80099786 * fade) >> 8);
    dir[0] = D_8009979C;
    dir[1] = D_800997A0;
    dir[2] = D_800997A4;
    VectorNormal(dir, dir);
    Light_SetDirection(1, dir);
    Light_SetColor(1, (D_80099788 * fade) >> 8, (D_80099789 * fade) >> 8, (D_8009978A * fade) >> 8);
    Light_SetColor(2, 0, 0, 0);
    c = (fade << 5) >> 8;
    SetBackColor(c, c, c);
    src = D_800AF678;
    dst = D_800AF650;
    i = 0;
    do {
        v = *src;
        r = v & 0x1F;
        g = (v >> 5) & 0x1F;
        b = (v >> 10) & 0x1F;
        r = (r * fade) >> 8;
        g = (g * fade) >> 8;
        b = (b * fade) >> 8;
        i += 1;
        src++;
        *dst = r | ((g << 5) | 0x8000) | (b << 10);
        dst++;
    } while (i < 16);
    rect[0] = 0x2C0;
    rect[1] = 0x1FF;
    rect[2] = 0x10;
    rect[3] = 1;
    LoadImage(rect, D_800AF650);
    DrawSync(0);
}
