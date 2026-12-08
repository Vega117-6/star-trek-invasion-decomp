#include "common.h"
/** Obj_DrawEngineMeshes @ 0x80038ECC (SLUS_009.24) [confirmed]
 * Moves the 6 intensities +8..+0x12 towards 3000*speed/max(+0x30) (step 0x249), or towards the targets +0x18
 * (step 0x88 if obj+0x100 flag 0x4000000 is set), then calls Trk_DrawEngineMeshes on the list 0x80066988. Called
 * from Game_Main.
 */

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern s16 D_80058DCC;
s32 D_80056A80;
extern u8 *D_80066988[];
extern u8 *g_CurrentCamera;
extern s16 D_8005BE40;
extern s16 D_8005BE42;
extern s16 D_8005C000;
extern s16 D_8005C002;

s32 Math_ApproxDistance3(s32, s32, s32);
#define ABS(x) ((x) < 0 ? -(x) : (x))
void Trk_DrawEngineMeshes(u8 **, s32, s16);
void SetGeomScreen(s16);
int abs(int);

void Obj_DrawEngineMeshes(void) {
    s32 v[3];
    s32 i;
    u8 **p;
    u8 *obj;
    u8 *m;
    s32 far = 0xFA0;
    s32 j;
    u8 *q;
    s32 f;
    s32 dist;
    s32 lim;
    s32 val;
    s32 d;
    s32 cur;
    s32 tgt;
    s32 a;
    s32 r;
    u16 ut;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 x;
    s32 y;

    if (D_80058DCC == 0) {
        p = D_80066988;
        for (i = 0; i < D_80056A80; i++, p++) {
            obj = *p;
            if (F(obj, s8, 0xC) == 0) {
                continue;
            }
            m = F(obj, u8 *, 0);
            if (m == 0) {
                return;
            }
            if (F(obj, s32, 0x100) & 0x4000000) {
                q = m;
                for (j = 0; j < 6; j++) {
                    q = m + j * 2;
                    d = F(q, s16, 8) - F(q, s16, 0x18);
                    if (ABS(d) < 0x89) {
                        F(q, s16, 8) = F(q, s16, 0x18);
                    } else if (d >= 0) {
                        F(q, s16, 8) -= 0x88;
                    } else {
                        F(q, s16, 8) += 0x88;
                    }
                }
                continue;
            }
            x = F(m, s16, 0x6E);
            if (x != 0) {
                if (x == 5) {
                    F(m, s16, 0x8) = 0xFA0;
                    F(m, s16, 0xA) = 0xFA0;
                    F(m, s16, 0xC) = 0xFA0;
                    F(m, s16, 0xE) = 0xFA0;
                    F(m, s16, 0x10) = 0xFA0;
                    F(m, s16, 0x12) = 0xFA0;
                    continue;
                }
            }
            f = F(obj, s32, 0xFC);
            if (f & 0x60000) {
                if (F(obj, s32, 0x104) & 0x10000) {
                    v[0] = F(obj, s32, 0x14) - F(obj, s32, 0x20);
                    v[1] = F(obj, s32, 0x18) - F(obj, s32, 0x24);
                    v[2] = F(obj, s32, 0x1C) - F(obj, s32, 0x28);
                    dist = Math_ApproxDistance3(v[0], v[1], v[2]) << 8;
                } else {
                    if (f & 0x20000) {
                        x = D_8005BE40;
                        y = D_8005BE42;
                    } else {
                        x = D_8005C000;
                        y = D_8005C002;
                    }
                    if (x < 0) {
                        x = -x;
                    }
                    if (y < 0) {
                        y = -y;
                    }
                    x += y;
                    dist = x << 8;
                }
            } else {
                dist = abs(F(m, s32, 0x2C));
            }
            lim = F(m, s32, 0x30);
            if (lim < dist) {
                val = 0xFFF;
            } else if (lim != 0) {
                val = dist * 0xBB8 / lim;
            } else {
                val = -(dist != 0) & 0xBB8;
            }
            d = F(m, s16, 0x8) - val;
            if (ABS(d) < 0x24A) {
                F(m, s16, 0x8) = val;
            } else if (d >= 0) {
                F(m, s16, 0x8) -= 0x249;
            } else {
                F(m, s16, 0x8) += 0x249;
            }
            ut = F(m, u16, 0x8);
            F(m, u16, 0xC) = ut;
            F(m, u16, 0xA) = ut;
        }
    }
    if (D_80056A80 != 0) {
        Trk_DrawEngineMeshes(D_80066988, D_80056A80, D_80058DCC);
        SetGeomScreen(F(g_CurrentCamera, s16, 0xA8));
    }
    SetGeomScreen(F(g_CurrentCamera, s16, 0xA8));
}
