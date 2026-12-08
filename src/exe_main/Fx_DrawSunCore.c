#include "common.h"
/** Fx_DrawSunCore @ 0x80023E2C (SLUS_009.24) [confirmed]
 * renamed: it is not the corona but the solid core of the sun; queues 16 opaque POLY_F3 (tag 4 words, code 0x20)
 * as a fan from the screen centre through the 17 points of ring 0 of Fx_CreateSun (radius size/2*0x28>>12,
 * offset sun+0), colour sun+0x230 (0xFFFFFF or 0xFFAAAA), points scaled by zoom param_4 if != 0x1000, in fixed
 * OT slot DAT_80056b1c+0x305C (index 0xC17) with Gfx_AddPrimLen; CPU position (added to the screen point); rings
 * 1-3 are drawn by Fx_DrawSunGlowRings.
 */

typedef struct { s16 x, y; } Vec2s;
typedef struct { s16 x, y, pad[2]; } Ent;
typedef struct { u8 pad[3]; u8 len; s32 color; s32 v0; s32 v1; s32 v2; } TriPrim;
extern TriPrim *D_80056B18;
extern s32 D_80056B1C;
void Gfx_AddPrimLen(s32 ot, void *prim, s32 len);

void Fx_DrawSunCore(Ent *offs, Vec2s *center, s32 color, s32 scale) {
    Vec2s tmp;
    TriPrim *p;
    Ent *a;
    Ent *b;
    s32 i;
    s32 t;
    u8 *q;

    p = D_80056B18;
    a = offs;
    b = offs + 1;
    if (scale == 0x1000) {
        for (i = 0; i < 16; i++) {
            q = (u8 *)p + 7;
            *(s32 *)(q + 1) = *(s32 *)center;
            tmp.x = center->x + a->x;
            tmp.y = center->y + a->y;
            *(s32 *)(q + 5) = *(s32 *)&tmp;
            tmp.x = center->x + b->x;
            tmp.y = center->y + b->y;
            t = *(s32 *)&tmp;
            q[-4] = 4;
            *(s32 *)(q - 3) = color;
            *(s32 *)(q + 9) = t;
            q[0] = 0x20;
            Gfx_AddPrimLen(D_80056B1C + 0x305C, p, 0x04000000);
            p++;
            a++;
            b++;
        }
    } else {
        for (i = 0; i < 16; i++) {
            q = (u8 *)p + 7;
            *(s32 *)(q + 1) = *(s32 *)center;
            tmp.x = center->x + ((a->x * scale) >> 12);
            tmp.y = center->y + ((a->y * scale) >> 12);
            *(s32 *)(q + 5) = *(s32 *)&tmp;
            tmp.x = center->x + ((b->x * scale) >> 12);
            tmp.y = center->y + ((b->y * scale) >> 12);
            t = *(s32 *)&tmp;
            q[-4] = 4;
            *(s32 *)(q - 3) = color;
            *(s32 *)(q + 9) = t;
            q[0] = 0x20;
            Gfx_AddPrimLen(D_80056B1C + 0x305C, p, 0x04000000);
            p++;
            a++;
            b++;
        }
    }
    D_80056B18 = p;
}
