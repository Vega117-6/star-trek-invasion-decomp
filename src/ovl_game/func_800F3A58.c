/** Reticle_DrawWeaponCharge @ 0x800F3A58 (GAME.OVL) [confirmed]
 * Charge ratio (0x80058C9C+0x28/+0x2A over weapon time 0x8011A5F4 or 0x8011AC44) in 0..0x1000: ratio>>10 full
 * quadrants plus one partial around the reticle +0x44, semi-transparent textured polygons (codes 0x2E quad, 0x26
 * triangle), brightness +0xB0 rises by 0x88 and falls by 0x111, pulses on 4 quadrants.
 */
#include "common.h"

typedef struct Pt { s16 x; s16 y; } Pt;

typedef struct PolyFT4 {
    u32 tag;
    u32 code;
    Pt xy0;
    u32 uv0;
    Pt xy1;
    u32 uv1;
    Pt xy2;
    u32 uv2;
    Pt xy3;
    u32 uv3;
} PolyFT4;

typedef struct PolyFT3 {
    u32 tag;
    u32 code;
    Pt xy0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad;
} PolyFT3;

typedef struct ChargeRet {
    u8 pad00[0xC];
    s16 sizeA;
    s16 sizeB;
    u8 pad10[0x44 - 0x10];
    Pt pos;
    u8 pad48[0xAC - 0x48];
    s32 charge;
    s32 bright;
    u8 padB4[0xC4 - 0xB4];
    s32 otIndex;
} ChargeRet;

typedef struct Cam {
    u8 pad00[0x28];
    s16 heat;
    s16 ammo;
    u8 pad2C[0x98 - 0x2C];
    s16 mode;
} Cam;

typedef struct Weapon { u8 pad00[0x8A]; s16 heatSlot; u8 pad8C[2]; s16 ammoSlot; u8 pad90[0x1C0 - 0x90]; } Weapon;
typedef struct HeatInfo { u8 pad00[0x14]; s16 max; u8 pad16[0x20 - 0x16]; } HeatInfo;
typedef struct AmmoInfo { u8 pad00[0x1C]; s16 max; u8 pad1E[0x2C - 0x1E]; } AmmoInfo;

extern Cam *D_80058C9C;
extern Cam *D_80058C98;
extern s16 D_80058DCC;
extern Weapon D_8005BDA8[];
extern HeatInfo D_8011A5E0[][15];
extern AmmoInfo D_8011AC28[][15];
typedef struct UvSet { u8 u0, v0; u16 clut; u8 u1, v1; u16 tpage; u8 u2, v2; u16 pad2; u8 u3, v3; u16 pad3; } UvSet;
extern UvSet D_8011E0D0[];
extern u8 *D_80056B18;
extern u32 *D_80056B1C;
extern s32 D_800569BC;

s32 rsin(s32);
s32 rcos(s32);
s32 Gfx_ScaleColor(s32, s32);
void Gfx_AddPrimLen(void *, void *, s32);

void Reticle_DrawWeaponCharge(ChargeRet *r) {
    Pt *pos;
    s32 charge;
    s32 noCharge;
    HeatInfo *heat;
    AmmoInfo *ammo;
    s32 count;
    s32 frac;
    s32 color;
    s32 size;
    s32 w, h;
    s32 i;
    s32 sn, cs;
    s32 a, b, c, d;
    s32 a2, b2, c2, d2;
    PolyFT4 *q;
    PolyFT3 *t, *tri, *triLow;
    UvSet *uv;
    s16 mode;

    charge = 0;
    noCharge = 0;
    uv = D_8011E0D0;
    pos = &r->pos;
    if (*(s32 *)&D_80058C9C->heat != 0) {
        heat = &D_8011A5E0[D_80058DCC][D_8005BDA8[D_80058DCC].heatSlot];
        ammo = &D_8011AC28[D_80058DCC][D_8005BDA8[D_80058DCC].ammoSlot];
        if (heat->max != 0 && D_80058C9C->heat != 0) {
            charge = (D_80058C9C->heat << 12) / heat->max;
        } else {
            charge = 0;
            if (ammo->max != 0 && D_80058C9C->ammo != 0) {
                charge = (D_80058C9C->ammo << 12) / ammo->max;
            }
        }
    }
    if (charge == 0) {
        noCharge = 1;
        if (r->bright < 0x111) {
            r->bright = 0;
            return;
        }
        charge = r->charge;
        r->bright -= 0x111;
    } else {
        r->charge = charge;
        r->bright += 0x88;
        if (r->bright >= 0x1000) {
            r->bright = 0xFFF;
        }
    }
    count = charge >> 10;
    frac = charge & 0x3FF;
    if (count == 4) {
        color = 0x606060;
        if (noCharge == 0) {
            r->bright = (rsin(D_800569BC << 8) >> 2) + 0x800;
        }
    } else {
        color = 0x884040;
    }
    color = Gfx_ScaleColor(color, r->bright);
    mode = D_80058C98->mode;
    if (mode == 1) {
        size = r->sizeB;
    } else if (mode == 6) {
        size = r->sizeB;
    } else {
        size = r->sizeA;
    }
    size += 4;
    if (charge <= 0x100) {
        return;
    }
    w = size;
    charge = w >> 1;
    for (i = 0; i < count; i++) {
        switch (i) {
        case 2:
            w = -w;
            break;
        case 1:
        case 3:
            charge = -charge;
            break;
        }
        q = (PolyFT4 *)D_80056B18;
        q->xy0.x = pos->x;
        q->xy0.y = pos->y - charge;
        q->xy1.x = pos->x + w;
        q->xy1.y = pos->y - charge;
        q->xy2.x = pos->x;
        q->xy2.y = pos->y;
        q->xy3.x = pos->x + w;
        q->xy3.y = pos->y;
        q->uv0 = *(u32 *)&uv->u0;
        q->uv1 = *(u32 *)&uv->u1;
        q->uv2 = *(u32 *)&uv->u2;
        q->uv3 = *(u32 *)&uv->u3;
        q->code = color | 0x2E000000;
        Gfx_AddPrimLen(D_80056B1C + r->otIndex, q, 0x9000000);
        D_80056B18 += 0x28;
    }
    w = size;
    charge = w >> 1;
    sn = rsin(count << 10);
    cs = rcos(count << 10);
    if (frac >= 0x200) {
        s32 pa, pb, pc, pd;
        pa = sn * w;
        pb = cs * charge;
        pc = cs * w;
        pd = sn * charge;
        w = pa >> 12;
        b = pb >> 12;
        c = pc >> 12;
        d = pd >> 12;
        t = (PolyFT3 *)D_80056B18;
        *(s32 *)&t->xy0 = *(s32 *)pos;
        t->x1 = pos->x + w;
        t->y1 = pos->y - b;
        t->x2 = pos->x + w + c;
        t->y2 = pos->y - b + d;
        t->clut = uv->clut;
        t->tpage = uv->tpage;
        t->uv0 = *(u16 *)&uv->u2;
        t->uv1 = *(u16 *)&uv->u3;
        *(u16 *)&t->u2 = *(u16 *)&uv->u1;
        t->code = color | 0x26000000;
        Gfx_AddPrimLen(D_80056B1C + r->otIndex, t, 0x7000000);
        tri = (PolyFT3 *)D_80056B18;
        frac &= 0x1FF;
        D_80056B18 += 0x20;
        if (frac == 0) {
            return;
        }
        *(s32 *)&tri[1].xy0 = *(s32 *)pos;
        tri[1].x1 = pos->x + w + c;
        tri[1].y1 = pos->y - b + d;
        tri[1].x2 = pos->x + ((w * (0x200 - frac)) >> 9) + c;
        tri[1].y2 = pos->y - ((b * (0x200 - frac)) >> 9) + d;
        tri[1].clut = uv->clut;
        tri[1].tpage = uv->tpage;
        tri[1].uv0 = *(u16 *)&uv->u2;
        tri[1].uv1 = *(u16 *)&uv->u1;
        tri[1].u2 = uv->u1 + (((uv->u3 - uv->u1) * frac) >> 9);
        ((PolyFT3 *)D_80056B18)->v2 = uv->v1 + (((uv->v3 - uv->v1) * frac) >> 9);
        t = (PolyFT3 *)D_80056B18;
        t->code = color | 0x26000000;
        Gfx_AddPrimLen(D_80056B1C + r->otIndex, t, 0x7000000);
        D_80056B18 += 0x20;
    } else {
        if (frac <= 0) {
            return;
        }
        a2 = sn * w;
        b2 = cs * charge;
        c2 = cs * w;
        d2 = sn * charge;
        frac &= 0x1FF;
        triLow = (PolyFT3 *)D_80056B18;
        *(s32 *)&triLow->xy0 = *(s32 *)pos;
        a2 >>= 12;
        triLow->x1 = pos->x + a2;
        b2 >>= 12;
        triLow->y1 = pos->y - b2;
        triLow->x2 = pos->x + a2 + (((c2 >> 12) * frac) >> 9);
        triLow->y2 = pos->y - b2 + (((d2 >> 12) * frac) >> 9);
        triLow->clut = uv->clut;
        triLow->tpage = uv->tpage;
        triLow->uv0 = *(u16 *)&uv->u2;
        triLow->uv1 = *(u16 *)&uv->u3;
        triLow->u2 = uv->u3 + (((uv->u1 - uv->u3) * frac) >> 9);
        ((PolyFT3 *)D_80056B18)->v2 = uv->v3 + (((uv->v1 - uv->v3) * frac) >> 9);
        t = (PolyFT3 *)D_80056B18;
        t->code = color | 0x26000000;
        Gfx_AddPrimLen(D_80056B1C + r->otIndex, t, 0x7000000);
        D_80056B18 += 0x20;
    }
}
