/** Fx_CreateSpaceDebrisField @ 0x80090290 (GAME.OVL) [confirmed]
 * Verified: on first call loads 6 models Trk_LoadByIndex(0xD0..0xD5,1) into 0x8011B7E8 (6 shorts), otherwise
 * frees the previous field; Mem_Alloc(n*0x4C), DAT_80058E04=1; per element: position = camera (DAT_80058C98+8..)
 * + Math_RandRangeSigned(4000,250000) per axis (+0..+8), velocity +0x10..+0x18 = unit vector of the absolute
 * position of param_3 (or its reference +0x1C; no drift if 0/-1) for param_4 +-25%, matrix +0x20 with random
 * rotation 0..0xFFF, color param_2 split into shorts at +0x40/+0x42/+0x44, counter +0x46=0, variant Rand(0,3) at
 * +0x48, random model of the 6 at +0x4A. Called by Script_Cmd_CreateDebrisField (800A37E0). Note: drift is
 * toward the object's absolute direction, not relative to the element.
 */
#include "common.h"

typedef struct Particle {
    s32 pos[3];
    u8 pad0C[4];
    s32 vel[3];
    u8 pad1C[4];
    s16 mat[16];
    s16 col[3];
    s16 zero;
    s16 shape;
    s16 kind;
} Particle;

typedef struct Cam {
    u8 pad0[8];
    s32 pos[3];
} Cam;

typedef struct Target {
    u8 pad0[8];
    s32 pos[3];
    u8 pad14[8];
    struct Target *inner;
} Target;

typedef struct Inner {
    u8 pad0[0x14];
    s32 pos[3];
} Inner;

s32 Math_NormalizeVector(s32 *a, s32 *b);
s32 Math_RandRange(s32 lo, s32 hi);
s32 Math_RandRangeSigned(s32 lo, s32 hi);
void Math_RotateMatrixYXZ(s16 *m, s32 x, s32 y, s32 z);
void Math_SetIdentityMatrix(s16 *m);
void *Mem_Alloc(s32 size);
void Mem_Free(void *p);
s16 Trk_LoadByIndex(s32 idx, s32 flag);

typedef struct DebrisGlobals {
    Particle *list;
    s32 count;
    u16 kinds[6];
} DebrisGlobals;
extern DebrisGlobals D_8011B7E0;
extern s16 D_80058E04;
extern Cam *D_80058C98;

void Fx_CreateSpaceDebrisField(s32 count, s32 color, Target *target, s32 speed) {
    s32 i;
    Particle *p;
    s32 c[3];
    s32 rx, ry, rz;
    s32 scale;

    if (D_8011B7E0.list != 0) {
        Mem_Free(D_8011B7E0.list);
    } else {
        for (i = 0; i < 6; i++) {
            D_8011B7E0.kinds[i] = Trk_LoadByIndex((i + 0xD0) & 0xFFFF, 1);
        }
    }
    D_8011B7E0.count = count;
    p = Mem_Alloc(count * 76);
    D_8011B7E0.list = p;
    D_80058E04 = 1;
    for (i = 0; i < count; p++, i++) {
        c[0] = D_80058C98->pos[0];
        c[1] = D_80058C98->pos[1];
        c[2] = D_80058C98->pos[2];
        c[0] += Math_RandRangeSigned(4000, 250000);
        c[1] += Math_RandRangeSigned(4000, 250000);
        c[2] += Math_RandRangeSigned(4000, 250000);
        p->pos[0] = c[0];
        p->pos[1] = c[1];
        p->pos[2] = c[2];
        p->kind = D_8011B7E0.kinds[Math_RandRange(0, 5)];
        p->shape = Math_RandRange(0, 3);
        Math_SetIdentityMatrix(p->mat);
        rx = Math_RandRange(0, 0xFFF);
        ry = Math_RandRange(0, 0xFFF);
        rz = Math_RandRange(0, 0xFFF);
        Math_RotateMatrixYXZ(p->mat, rx, ry, rz);
        p->col[0] = color & 0xFF;
        p->col[1] = (color >> 8) & 0xFF;
        p->col[2] = (color >> 16) & 0xFF;
        p->zero = 0;
        if (target != 0) {
            if (target != (Target *)-1) {
                if (target->inner != 0) {
                    p->vel[0] = ((Inner *)target->inner)->pos[0];
                    p->vel[1] = ((Inner *)target->inner)->pos[1];
                    p->vel[2] = ((Inner *)target->inner)->pos[2];
                } else {
                    p->vel[0] = target->pos[0];
                    p->vel[1] = target->pos[1];
                    p->vel[2] = target->pos[2];
                }
                Math_NormalizeVector(p->vel, p->vel);
                scale = speed + Math_RandRange(-speed >> 2, speed >> 2);
                p->vel[0] = (p->vel[0] * scale) >> 12;
                p->vel[1] = (p->vel[1] * scale) >> 12;
                p->vel[2] = (p->vel[2] * scale) >> 12;
                goto next;
            }
        }
        p->vel[2] = 0;
        p->vel[1] = 0;
        p->vel[0] = 0;
        next:;
    }
}
