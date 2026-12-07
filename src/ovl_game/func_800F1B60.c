/** Hud_DrawSprite @ 0x800F1B60 (GAME.OVL) [confirmed]
 * Builds a SPRT (SetSprt, GetClut) from a 16-byte sprite record of 0x8011E61C (u/v, w/4, h, clut x/y) plus a
 * DR_MODE (SetDrawMode) and links them into the ordering table 0x80056B1C at the given index.
 */
#include "common.h"

typedef struct SPRT {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

typedef struct CVECTOR {
    u8 r, g, b, cd;
} CVECTOR;

typedef struct DR_MODE {
    u32 tag;
    u32 code[2];
} DR_MODE;

typedef struct HudImage {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    s16 clutX;
    s16 clutY;
} HudImage;

extern void SetSprt(SPRT *p);
extern u16 GetClut(s32 x, s32 y);
extern void SetDrawMode(DR_MODE *p, s32 dfe, s32 dtd, s32 tpage, void *tw);

extern u8 *D_80056B18;
extern u32 *D_80056B1C;
extern s32 D_800569B0;
extern s32 D_8011925C;
extern s32 D_8011E608;

void Hud_DrawSprite(HudImage *img, s32 x, s32 y, s32 semi, s32 color, s32 layer) {
    SPRT *sp;
    DR_MODE *dm;
    s32 tpage;
    CVECTOR rgbc;
    s32 uu, vv, hh;
    u32 tag;
    s32 tp;

    if (layer >= 0) {
        sp = (SPRT *)D_80056B18;
        D_80056B18 = (u8 *)(sp + 1);
        SetSprt(sp);
        sp->clut = GetClut(img->clutX, img->clutY);
        *(s32 *)&rgbc = color + (semi != 0 ? 0x66000000 : 0x64000000);
        uu = img->x;
        vv = img->y & 0xFF;
        sp->x0 = x;
        sp->y0 = y;
        tag = sp->tag;
        sp->w = img->w << 2;
        hh = img->h;
        sp->u0 = (uu & 0x3F) << 2;
        sp->v0 = vv;
        *(s32 *)&sp->r0 = *(s32 *)&rgbc;
        sp->h = hh;
        tag &= 0xFF000000;
        tag |= D_80056B1C[layer] & 0xFFFFFF;
        sp->tag = tag;
        D_80056B1C[layer] = (D_80056B1C[layer] & 0xFF000000) | ((u32)sp & 0xFFFFFF);
        if (D_8011925C != 0) {
            tp = (img->y >> 4) & 0x10;
            tp |= ((img->x & 0x3FF) >> 6) | 0x40;
            tpage = tp | ((img->y & 0x200) << 2);
        } else {
            tp = (img->y >> 4) & 0x10;
            tp |= ((img->x & 0x3FF) >> 6) | 0x20;
            tpage = tp | ((img->y & 0x200) << 2);
        }
        dm = (DR_MODE *)D_80056B18;
        D_8011E608 = tpage;
        SetDrawMode(dm, 0, D_800569B0, tpage, 0);
        dm->tag = (dm->tag & 0xFF000000) | (D_80056B1C[layer] & 0xFFFFFF);
        D_80056B1C[layer] = (D_80056B1C[layer] & 0xFF000000) | ((u32)dm++ & 0xFFFFFF);
        D_80056B18 = (u8 *)dm;
    }
}
