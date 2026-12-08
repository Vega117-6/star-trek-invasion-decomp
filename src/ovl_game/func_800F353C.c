#include "common.h"
/** Reticle_DrawLeadIndicator @ 0x800F353C (GAME.OVL) [confirmed]
 * Predicts pos + (pos - previous pos +0x20) * distance/(ship speed + projectile speed from
 * 0x8011C308+weapon*0x34+4 *2), projects with RotTransPers, smooths in +0x48/+0x4A (3/4), sets +0x50=1 if within
 * 10x5 px of the reticle +0x44/+0x46 and draws Reticle_DrawLeadMarker plus a semi-transparent line (0x42).
 */

#define ABS(x) ({ s32 _t = (x); _t < 0 ? -_t : _t; })
typedef struct Cam {
    s32 pad0;
    s32 pad4;
    s32 x;
    s32 y;
    s32 z;
} Cam;

typedef struct Target {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    s32 px;
    s32 py;
    s32 pz;
    u8 pad2C[0xD0];
    s32 flags;
    u8 pad100[0x3C];
    s32 dist;
} Target;

typedef struct Reticle {
    u8 pad0[0x18];
    Target *target;
    u8 pad1C[8];
    s16 x;
    s16 y;
    u8 pad28[0xE];
    s16 aux;
    u8 pad38[0xC];
    s16 lastX;
    s16 lastY;
    s16 smoothX;
    s16 smoothY;
    s32 dist;
    s32 locked;
} Reticle;

typedef struct Prim {
    s32 pad0;
    s32 color;
    s32 a;
    s32 b;
} Prim;

s32 Gfx_AddPrimByDepthLen(s32, void *, s32);
s32 Math_ApproxDistance3(s32, s32, s32);
s32 Math_NormalizeVector(s32 *, s32 *);
s32 Obj_GetSpeed(s32);
s32 Reticle_DrawLeadMarker(void *, s16 *, s16, s32, s32);
s32 RotTransPers(s16 *, s16 *, s32 *, s32 *);
s32 SetRotMatrix(s32 *);
s32 SetTransMatrix(s32 *);
s32 Ship_GetDistance(void *, s32);
extern Prim *D_80056B18;
extern s16 D_80058DCC[];
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern u8 D_8005BE32[];
extern s32 D_80115ED8;
extern s32 D_80115ED4;
extern s16 D_8011E164;
extern u8 *D_8011C308;
extern Cam *D_80058C98;

typedef struct PWeap { s32 pad0; s32 pad4; s32 type; u8 padC[0x14]; } PWeap;
typedef struct PlayerW { u8 pad0[0x8A]; s16 primary; u8 pad8C[0x1C0 - 0x8C]; } PlayerW;
extern PlayerW D_8005BDA8[];
extern PWeap D_8011A5E0[][15];
void Reticle_DrawLeadIndicator(Reticle *r) {
    s32 v[3];
    s32 d[3];
    s16 in[3];
    s16 out[2];
    u8 col[4];
    s32 n[3];
    s32 tmp[2];
    Target *t;
    PWeap *e;
    s32 dist;
    s32 a1, a2, a3, fade;
    s32 sh;
    s32 s;
    s32 x, y;
    s32 sc;
    s32 *m;
    s32 bright;
    s32 dx, dy;
    Cam *cam;
    s32 cz;

    r->dist = 0x3A98;
    r->locked = 0;
    e = &D_8011A5E0[D_80058DCC[0]][D_8005BDA8[D_80058DCC[0]].primary];
    t = r->target;
    if (t != 0) {
        if (t->flags & 0x80) {
            r->dist = t->dist;
        } else {
            r->dist = Ship_GetDistance(t, *(s32 *)((u8 *)D_80058C98 + 4));
        }
        if (!(t->flags & 0x100000)) {
            s32 sp;
            if (D_80058DCC[0] != 0) {
                sp = D_80115ED8;
            } else {
                sp = D_80115ED4;
            }
            if (e->type != 1) {
                dist = r->dist;
                if (D_8011E164 != 0) {
                    s = *(u16 *)(D_8011C308 + 0x47C);
                } else {
                    s = Obj_GetSpeed(sp);
                    if (s < 0) {
                        s = 0;
                        fade = 0;
                    }
                    s = s + *(u16 *)(D_8011C308 + e->type * 0x34 + 4) * 2;
                }
                sc = (dist * 16) / s;
                v[0] = t->x + (((t->x - t->px) * sc) >> 4);
                v[1] = t->y + (((t->y - t->py) * sc) >> 4);
                v[2] = t->z + (((t->z - t->pz) * sc) >> 4);
                cam = D_80058C98;
                d[0] = v[0] - cam->x;
                d[1] = v[1] - cam->y;
                d[2] = v[2] - cam->z;
                sh = 0;
                a1 = (__builtin_abs(d[0]) | __builtin_abs(d[1]) | __builtin_abs(d[2])) >> 14;
                while (a1 != 0) {
                    a1 >>= 1;
                    sh++;
                }
                D_8005B414[0] = 0;
                D_8005B418 = 0;
                D_8005B41C = 0;
                m = D_8005B414 - 5;
                in[0] = d[0] >> sh;
                in[1] = d[1] >> sh;
                in[2] = d[2] >> sh;
                SetRotMatrix(m);
                SetTransMatrix(m);
                RotTransPers(in, (s16 *)out, tmp, tmp);
                n[0] = (out[0] - r->x) * 2;
                n[1] = out[1] - r->y;
                n[2] = 0;
                if (Math_ApproxDistance3(n[0], n[1], 0) > 0xF0) {
                    Math_NormalizeVector(n, n);
                    x = n[0] * 0xF0;
                    n[0] = x >> 12;
                    n[1] = (n[1] * 0xF0) >> 12;
                    n[0] = x >> 13;
                    out[0] = r->x + n[0];
                    out[1] = r->y + n[1];
                }
                r->smoothX = (r->smoothX * 3 + out[0]) >> 2;
                r->smoothY = (r->smoothY * 3 + out[1]) >> 2;
                if (__builtin_abs(out[0] - r->lastX) < 10) {
                    if (__builtin_abs(out[1] - r->lastY) < 5) {
                        r->locked = 1;
                    }
                }
                if (dist < 0x186A0) {
                    fade = 0xFF;
                } else if (dist > 0x249F0) {
                    fade = 0;
                } else {
                    fade = ((0x249F0 - dist) << 8) / 50000;
                }
                bright = Reticle_DrawLeadMarker(r, out, r->aux, (fade * 0x19) >> 5, 0);
                col[0] = (bright << 6) >> 8;
                col[1] = (bright << 6) >> 8;
                col[2] = (bright * 0xFF) >> 8;
                col[3] = 0x42;
                *(s32 *)((u8 *)D_80056B18 + 8) = *(s32 *)out;
                *(s32 *)((u8 *)D_80056B18 + 0xC) = *(s32 *)&r->x;
                *(s32 *)((u8 *)D_80056B18 + 4) = *(s32 *)col;
                Gfx_AddPrimByDepthLen(0x1D4C, D_80056B18, 0x3000000);
                D_80056B18 = (Prim *)((u8 *)D_80056B18 + 0x10);
            }
        }
    }
}
