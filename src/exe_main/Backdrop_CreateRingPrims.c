/** Backdrop_CreateRingPrims @ 0x80032DB8 (SLUS_009.24) [confirmed]
 * Verified: calls Backdrop_InitRingTables, then Mem_Alloc(0x2800) = 2 sets x 128 POLY_FT4 of 0x28 bytes (tag len
 * 9) with code 0x2E (FT4 0x2C + semi-transparent), RGB colour = param_2; sprite = *0x80056B68 +
 * (0x118+param_3)*0x10 (fields: +0 x TPage/u, +2 y/flag, +4 width in 4-px words, +6 height, +8 x CLUT, +0xA y
 * CLUT); CLUT = y<<6|x>>4&0x3F; TPage = x>>6 | y bit | 0x20 (semi-transparency mode 1, additive) | bit 9
 * shifted; each quad maps the whole sprite rectangle (same UVs in all 128 quads), 4-bit texture. Called from
 * Mission_SpawnBackdropObject (GAME 0x8008A524) if param_5!=0, once per viewport (obj+0x7C/+0x80).
 */
#include "common.h"

typedef struct RingDef {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u16 clutX;
    u16 clutY;
    s32 pad[1];
} RingDef;

typedef struct PolyFT4 {
    u32 tag;
    u32 rgbCode;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

extern void Backdrop_InitRingTables(void);
extern PolyFT4 *Mem_Alloc(s32);
extern u8 *D_80056B68;

PolyFT4 *Backdrop_CreateRingPrims(s32 arg0, u32 rgb, s32 index) {
    RingDef *def;
    PolyFT4 *buf;
    PolyFT4 *p;
    s32 pass;
    s32 j;
    s32 i;
    s32 v;
    s32 step;
    s32 u0;
    s32 u1;
    s32 c;
    s32 tmp;

    Backdrop_InitRingTables();
    def = (RingDef *)(D_80056B68 + 0x1180) + index;
    buf = Mem_Alloc(0x2800);
    p = buf;
    v = def->y + def->h - 1;
    step = (def->y & 0xFF) - v;
    c = (def->x & 0x3F) * 4;
    u0 = c;
    tmp = u0 + def->w * 4;
    u1 = tmp - 1;
    for (pass = 0; pass < 2; pass++) {
        c = def->y;
        tmp = def->h;
        v = c + tmp - 1;
        for (j = 0; j < 1; j++) {
            for (i = 0; i < 0x80; i++) {
                p->clut = (def->clutY << 6) | ((def->clutX >> 4) & 0x3F);
                p->tpage = ((1 & 3) << 5) | ((def->y & 0x100) >> 4) | ((def->x & 0x3FF) >> 6) | ((def->y & 0x200) << 2);
                c = 9;
                ((u8 *)p)[3] = c;
                p->uv0 = (v << 8) + u0;
                p->uv1 = (v << 8) + u1;
                p->uv2 = u0 + ((v + step) << 8);
                p->uv3 = u1 + ((v + step) << 8);
                p->rgbCode = rgb;
                c = 0x2E;
                ((u8 *)p)[7] = c;
                p++;
            }
            v += step;
        }
    }
    return buf;
}
