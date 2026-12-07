/** Obj_RenderWithWobble @ 0x800319A8 (SLUS_009.24) [confirmed]
 * Saves position and matrix, applies the offsets ext+0xDC/+0xE8 and rotates on Z according to ext+0x127. The
 * jolts depend on the ratio of current speed ext+0x2C to max speed ext+0x30. Calls the draw callback +0x40 and
 * restores position and matrix.
 */
#include "common.h"

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

typedef struct Mat32 { s32 w[8]; } Mat32;
typedef struct Wobble { s32 v[18]; u8 mode, step, flag, angle; } Wobble;
typedef struct Vec4 { s32 w[4]; } Vec4;

extern void Math_CopyMatrixRot(s32 *, void *);
extern void Math_RotateMatrixZ(void *, s32 *, s32);
extern s16 D_80058DCC;
extern s32 g_RandomSeed;

#define RAND(dst) \
    g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5); \
    dst = g_RandomSeed & 0x7FFFFFFF

void Obj_RenderWithWobble(u8 *obj) {
    Mat32 savedMat;
    s32 rot[8];
    Vec4 savedPos;
    s32 rnd[3];
    u8 *owner;
    Wobble *w;
    u8 *cfg;
    u8 *cfg2;
    u8 *r;
    s32 a2, t0, a0, v1, x;
    s8 ang;
    u8 mode;

    owner = F(obj, u8 *, 0);
    savedMat = *(Mat32 *)(obj + 0x10C);
    savedPos = *(Vec4 *)(obj + 0x14);
    F(obj, s32, 0x14) += (F(owner, s32, 0xDC) + F(owner, s32, 0xE8)) >> 8;
    F(obj, s32, 0x18) += (F(owner, s32, 0xE0) + F(owner, s32, 0xEC)) >> 8;
    F(obj, s32, 0x1C) += (F(owner, s32, 0xE4) + F(owner, s32, 0xF0)) >> 8;
    w = (Wobble *)(owner + 0xDC);
    if (F(owner, u8, 0x126) != 0) {
        if (F(F(obj, u8 *, 0), s32, 0x2C) != 0) {
            if (D_80058DCC != 0) {
                goto rare;
            }
            mode = F(owner, u8, 0x124);
            if (mode == 0) {
                goto pick;
            } else if (mode == 32) {
                if (F(owner, u8, 0x125) == 1) {
                    F(owner, s32, 0x10C) = F(owner, s32, 0xE8) + F(owner, s32, 0xF4);
                    F(owner, s32, 0x110) = F(owner, s32, 0xEC) + F(owner, s32, 0xF8);
                    F(owner, s32, 0x114) = F(owner, s32, 0xF0) + F(owner, s32, 0xFC);
                }
                F(owner, s32, 0xE8) += 0x1E + F(owner, s32, 0xF4) * F(owner, u8, 0x125) / 36;
                F(owner, s32, 0xEC) += 0x1E + F(owner, s32, 0xF8) * F(owner, u8, 0x125) / 36;
                F(owner, s32, 0xF0) += 0x1E + F(owner, s32, 0xFC) * F(owner, u8, 0x125) / 36;
                F(owner, u8, 0x125) += 1;
                if (F(owner, u8, 0x125) == 0xC) {
                    F(owner, u8, 0x124) -= 1;
                    F(owner, u8, 0x125) -= 1;
                    F(owner, s32, 0xE8) = F(owner, s32, 0x10C);
                    F(owner, s32, 0xEC) = F(owner, s32, 0x110);
                    F(owner, s32, 0xF0) = F(owner, s32, 0x114);
                }
            } else if (mode == 1) {
                if (F(owner, u8, 0x125) == 0xB) {
                    F(owner, s32, 0x10C) = F(owner, s32, 0xE8) + F(owner, s32, 0xF4);
                    F(owner, s32, 0x110) = F(owner, s32, 0xEC) + F(owner, s32, 0xF8);
                    F(owner, s32, 0x114) = F(owner, s32, 0xF0) + F(owner, s32, 0xFC);
                }
                F(owner, s32, 0xE8) += 0x1E + F(owner, s32, 0xF4) * F(owner, u8, 0x125) / 36;
                F(owner, s32, 0xEC) += 0x1E + F(owner, s32, 0xF8) * F(owner, u8, 0x125) / 36;
                F(owner, s32, 0xF0) += 0x1E + F(owner, s32, 0xFC) * F(owner, u8, 0x125) / 36;
                F(owner, u8, 0x125) -= 1;
                if (F(owner, u8, 0x125) == 0) {
                    F(owner, u8, 0x125) = 1;
                    F(owner, u8, 0x124) -= 1;
                    F(owner, s32, 0xE8) = F(owner, s32, 0x10C);
                    F(owner, s32, 0xEC) = F(owner, s32, 0x110);
                    F(owner, s32, 0xF0) = F(owner, s32, 0x114);
                }
            } else {
                s32 xx, yy, zz; u16 count;
                xx = F(owner, s32, 0xE8) + F(owner, s32, 0xF4);
                yy = F(owner, s32, 0xEC) + F(owner, s32, 0xF8);
                count = F(owner, volatile u8, 0x124) - 1;
                zz = F(owner, s32, 0xF0) + F(owner, s32, 0xFC);
                F(owner, s32, 0xE8) = xx;
                F(owner, s32, 0xEC) = yy;
                F(owner, s32, 0xF0) = zz;
                F(owner, u8, 0x124) = count;
            }
            if (w->mode == 0) {
pick:
                w->v[0] += w->v[15];
                w->v[1] += w->v[16];
                w->v[0] += w->v[17];
                {
                s32 denom, scaled;
                cfg = F(obj, u8 *, 0);
                v1 = F(cfg, s32, 0x30);
                a0 = F(cfg, s32, 0x2C);
                a2 = 0x800;
                if (a0 >= (v1 >> 1)) {
                    scaled = a0 >> 8;
                    denom = v1 >> 8;
                    v1 = (scaled << 14) / denom;
                    scaled <<= 12;
                    a2 = scaled / denom;
                    t0 = v1 * 2;
                    if (a2 > 0x1000) a2 = 0x1000;
                    if (t0 != 0) t0 = 0x4000;
                } else t0 = 0x2000;
                }
                g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
                rnd[0] = (g_RandomSeed & 0x7FFFFFFF) % a2;
                g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
                rnd[2] = (g_RandomSeed & 0x7FFFFFFF) % a2;
                g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
                rnd[1] = (g_RandomSeed & 0x7FFFFFFF) % t0;
                if (w->v[10] >= 0) {
                    rnd[1] = rnd[1] - t0;
                }
                w->v[6] = rnd[0] - w->v[9];
                w->v[7] = rnd[1] - w->v[10];
                w->v[8] = rnd[2] - w->v[11];
                w->v[9] = rnd[0];
                w->v[10] = rnd[1];
                w->v[11] = rnd[2];
                w->v[15] = w->v[6];
                w->v[16] = w->v[7];
                w->v[17] = w->v[8];
                w->v[6] >>= 5;
                w->v[7] >>= 5;
                w->v[8] >>= 5;
                w->v[3] = 0;
                w->v[4] = 0;
                w->v[5] = 0;
                w->angle = 0;
                w->mode = 0x20;
                w->step = 1;
            }
            cfg2 = F(obj, u8 *, 0);
            if (F(cfg2, s32, 0x2C) >= (F(cfg2, s32, 0x30) >> 3)) {
                if (w->mode >= 0x10) {
                    ang = w->angle + 1;
                } else {
                    ang = w->angle - 1;
                }
                w->angle = ang;
            } else {
                ang = (s8)w->angle;
                if (ang > 0) {
                    w->angle = ang - 1;
                } else if (ang < 0) {
                    w->angle = ang + 1;
                }
            }
            Math_RotateMatrixZ(obj + 0x10C, rot, (s8)w->angle);
            Math_CopyMatrixRot(rot, obj + 0x10C);
        }
    } else {
rare:
        if (F(F(obj, u8 *, 0), s32, 0x2C) != 0) {
            RAND(x);
            if (x == (x / 10) * 10) {
                w->flag = 1;
            }
        }
    }
    (*(void (**)(u8 *))(obj + 0x40))(obj);
    *(Mat32 *)(obj + 0x10C) = savedMat;
    F(obj, s32, 0x14) = savedPos.w[0];
    F(obj, s32, 0x18) = savedPos.w[1];
    F(obj, s32, 0x1C) = savedPos.w[2];
}
