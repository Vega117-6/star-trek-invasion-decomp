#include "common.h"
/** Borg_UpdateRingPods @ 0x801069B4 (GAME.OVL) [confirmed]
 * Positions the 6 pods 8011FDA0 around +0x5C8 with vector 80120650+i*16 rotated by 801206B0+i*0x2AA (+8011FDB8
 * on odd ones), copies the matrix; if (80117FC8&1)==0 resets +0x38/+0x3C/+0x78/+0x7C to 150; flashes when
 * shields/hull change.
 */

typedef struct { s32 v[4]; } V4;
typedef struct Ring {
    struct Pod *pods[6];
    s32 spin;
    u8 pad1C[0x8B0 - 0x1C];
    V4 pos[6];
    s16 angle;
} Ring;
typedef struct Pod {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x38 - 0x20];
    s32 f38, f3C;
    u8 pad2[0x78 - 0x40];
    s32 f78, f7C;
    u8 pad3[0xCC - 0x80];
    u8 c0, c1, c2, c3;
    u8 pad4[0x100 - 0xD0];
    u32 f100;
    u8 pad5[0x10C - 0x104];
    u8 rot[1];
} Pod;

typedef struct Target {
    u8 pad[0x14];
    s32 x, y, z;
} Target;

typedef struct Game {
    u8 pad[0x5C8];
    Target *target;
} Game;

extern Game *D_80117144;
extern s32 D_80117FC8;
extern s32 D_800569BC;
extern Pod *D_8011FDA0[];
extern s16 D_801206B0[];
extern void Math_SetIdentityMatrix(void *);
extern void Math_RotateMatrixY(void *, void *, s32);
extern void ApplyMatrixLV(void *, void *, void *);
extern void Math_CopyMatrixRot(void *, void *);

void Borg_UpdateRingPods(void) {
    s32 m1[8];
    s32 m2[8];
    s32 i;
    s32 ang;
    s32 mask;
    s32 k96;
    s16 *base;
    Ring *arr;
    Pod **p;
    Pod *pod;
    Game *g;
    s32 t;
    s32 t2;
    void *mp;

    if (!(D_80117FC8 & 1)) {
        i = 0;
        k96 = 0x96;
        for (; i < 6; i++) {
            pod = D_8011FDA0[i];
            pod->f38 = k96;
            pod->f78 = k96;
            pod->f3C = k96;
            pod->f7C = k96;
        }
    }
    Math_SetIdentityMatrix(m1);
    base = D_801206B0;
    Math_RotateMatrixY(m1, m1, *base);
    i = 0;
    mp = m2;
    mask = 0xFF;
    arr = (Ring *)((u8 *)base - 0x910);
    ang = 0;
    p = arr->pods;
    for (; i < 6; i++) {
        pod = *p;
        if (pod != 0) {
            Math_RotateMatrixY(m1, mp, ang);
            { s32 off = i << 4; V4 *tab = arr->pos; ApplyMatrixLV(mp, (V4 *)(off + (s32)tab), &pod->x); }
            if ((i & 1) && (t = arr->spin) != 0) {
                Math_RotateMatrixY(m1, mp, ang + t);
                Math_CopyMatrixRot(mp, pod->rot);
            } else {
                Math_CopyMatrixRot(m2, pod->rot);
            }
            g = D_80117144;
            pod->x += g->target->x;
            pod->y += g->target->y;
            t2 = pod->f38;
            pod->z += g->target->z;
            if (pod->f78 != t2 || pod->f7C != pod->f3C) {
                pod->c0 = mask >> (D_800569BC & 1);
                pod->c1 = mask >> (D_800569BC & 1);
                pod->f78 = t2;
                pod->f7C = pod->f3C;
                pod->f100 |= 0x100000;
                pod->c2 = mask >> (D_800569BC & 1);
                pod->c3 = 7;
            }
        }
        ang += 0x2AA;
        p++;
    }
}
