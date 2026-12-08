#include "common.h"
/** Cam_Update @ 0x8001E14C (SLUS_009.24) [confirmed]
 * camera of 0xB0 bytes (+0 target, +4 owner, +8 pos, +0x38 offset, +0x48 up, +0x58 matrix, +0x98 mode, +0xA6
 * octant mask, +0xA8 H, +0xAA/+0xAC target/current zoom, -100 per frame): modes 0/7 copy the matrix from
 * 0x8005BDA8/0x8005BF68; 1 damped follow (+0x9E, step +0xA2); 2/3 aim; view matrix 0x8005B400 with x*8/5 if
 * width 0x200 and y*0x100/0xF0 if PAL; '<<<' is a false positive.
 */

typedef struct { s16 m[3][3]; s16 pad; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;

typedef struct Obj {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0xFC - 0x20];
    s32 fFC;
    u8 pad100[4];
    s32 f104;
    u8 pad108[4];
    MATRIX mat;
} Obj;

typedef struct Camera {
    Obj *owner;
    Obj *self;
    s32 pos[3];
    u8 pad14[0x38 - 0x14];
    VECTOR offset;
    u8 pad48[0];
    s32 up[3];
    u8 pad54[4];
    MATRIX mat;
    u8 pad78[0x98 - 0x78];
    s16 mode;
    s16 f9A;
    s16 f9C;
    s16 f9E;
    u16 fA0;
    u16 fA2;
    u8 padA4[2];
    s16 fA6;
    s16 fA8;
    s16 fAA;
    s16 fAC;
} Camera;

typedef struct CamCfg {
    u8 pad0[0x1C];
    MATRIX mat;
    u8 pad3C[0x6E - 0x3C];
    s16 f6E;
    u8 pad70[0x78 - 0x70];
    s16 f78;
    u8 pad7A[0xE0 - 0x7A];
    s16 fE0;
    u8 padE2[0xF4 - 0xE2];
    s16 fF4;
    u8 padF6[2];
    s16 fF8;
    u8 padFA[0x108 - 0xFA];
    s16 f108;
    u8 pad10A[2];
    s16 f10C;
    u8 pad10E[0x168 - 0x10E];
    VECTOR f168;
} CamCfg;

extern s16 D_80059044;
extern s16 D_8005C370;
extern s16 D_8005C368;
extern s16 D_8005C372;
extern CamCfg D_8005BDA8;
extern CamCfg D_8005BF68;
typedef struct Anchor { u8 pad0[0x20]; s32 x, y, z; } Anchor;
typedef struct CamLink { s32 f0; Anchor *anchor; s32 pos[3]; } CamLink;
extern CamLink D_8005B5E8;
extern VECTOR D_8004F3B4;
extern SVECTOR D_8004F3C4[];
extern MATRIX D_8005B400;

void SetGeomScreen(s32 h);
void Math_CopyMatrixRot(MATRIX *src, MATRIX *dst);
void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
void Math_LookAtMatrix(VECTOR *dir, s32 *up, MATRIX *out);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
s32 Math_Sqrt(s32 v);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(void *m);
void RotTrans(SVECTOR *v, VECTOR *out, s32 *flag);

void Cam_Update(Camera *cam) {
    CamCfg *cfg;
    VECTOR target;
    VECTOR dir;
    VECTOR lookUp;
    VECTOR step;
    VECTOR delta;
    VECTOR out;
    s32 flag;
    s32 dist;
    s32 dx, dy, dz;
    s32 bits;
    s16 i;
    u16 base;
    s32 lim;
    SVECTOR *v;

    if (cam->fAA >= cam->fAC - 100) {
        cam->fAC = cam->fAA;
    } else {
        cam->fAC = cam->fAC - 100;
    }
    if (D_80059044 != 0) {
        cam->fA8 = D_8005C370;
    } else {
        cam->fA8 = (cam->fAC * D_8005C370) >> 12;
    }
    SetGeomScreen(cam->fA8);

    if (cam->owner == NULL || (cfg = &D_8005BF68, cam->owner->fFC & 0x20000)) {
        cfg = &D_8005BDA8;
    }

    switch (cam->mode) {
    case 0:
    case 7:
        if (cam->f9A != 0) {
            cam->mat.m[0][0] = -cfg->mat.m[0][0];
            cam->mat.m[1][0] = -cfg->mat.m[1][0];
            cam->mat.m[2][0] = -cfg->mat.m[2][0];
            cam->mat.m[0][1] = cfg->mat.m[0][1];
            cam->mat.m[1][1] = cfg->mat.m[1][1];
            cam->mat.m[2][1] = cfg->mat.m[2][1];
            cam->mat.m[0][2] = -cfg->mat.m[0][2];
            cam->mat.m[1][2] = -cfg->mat.m[1][2];
            cam->mat.m[2][2] = -cfg->mat.m[2][2];
        } else {
            Math_CopyMatrixRot(&cfg->mat, &cam->mat);
        }
        ApplyMatrixLV(&cfg->mat, &cfg->f168, (VECTOR *)cam->pos);
        if (cam == (Camera *)&D_8005B5E8) {
            D_8005B5E8.pos[0] += D_8005B5E8.anchor->x;
            D_8005B5E8.pos[1] += D_8005B5E8.anchor->y;
            D_8005B5E8.pos[2] += D_8005B5E8.anchor->z;
        } else {
            cam->pos[0] += cam->self->x;
            cam->pos[1] += cam->self->y;
            cam->pos[2] += cam->self->z;
        }
        break;
    case 1:
        if (cam->f9A != 0) {
            ApplyMatrixLV(&cam->owner->mat, &D_8004F3B4, (VECTOR *)cam->pos);
            cam->pos[0] += cam->owner->x;
            cam->pos[1] += cam->owner->y;
            cam->pos[2] += cam->owner->z;
            dir.vx = cam->owner->x - cam->pos[0];
            dir.vy = cam->owner->y - cam->pos[1];
            dir.vz = cam->owner->z - cam->pos[2];
        } else {
            dir.vx = cam->owner->x + cam->owner->mat.m[0][2] - cam->pos[0];
            dir.vy = cam->owner->y + cam->owner->mat.m[1][2] - cam->pos[1];
            dir.vz = cam->owner->z + cam->owner->mat.m[2][2] - cam->pos[2];
        }
        lookUp.vx = -cam->owner->mat.m[0][1] - cam->up[0];
        lookUp.vy = -cam->owner->mat.m[1][1] - cam->up[1];
        lookUp.vz = -cam->owner->mat.m[2][1] - cam->up[2];
        cam->up[0] += lookUp.vx >> 3;
        cam->up[1] += lookUp.vy >> 3;
        cam->up[2] += lookUp.vz >> 3;
        Math_LookAtMatrix(&dir, cam->up, &cam->mat);
        if (cam->f9A == 0) {
            ApplyMatrixLV(&cam->owner->mat, &cam->offset, &target);
            target.vx += cam->owner->x;
            target.vy += cam->owner->y;
            target.vz += cam->owner->z;
            if (cam->self->f104 & 0x10000) {
                delta.vx = target.vx - cam->pos[0];
                delta.vy = target.vy - cam->pos[1];
                delta.vz = target.vz - cam->pos[2];
                cam->pos[0] += (delta.vx * 1400) >> 12;
                cam->pos[1] += (delta.vy * 1400) >> 12;
                cam->pos[2] += (delta.vz * 1400) >> 12;
            } else {
                dx = target.vx - cam->pos[0];
                dy = target.vy - cam->pos[1];
                dz = target.vz - cam->pos[2];
                dist = Math_Sqrt(dx * dx + dy * dy + dz * dz);
                if (dist > 10000) {
                    cam->pos[0] = target.vx;
                    cam->pos[1] = target.vy;
                    cam->pos[2] = target.vz;
                }
                base = cam->fA0;
                cam->f9C = base;
                if (cfg->fE0 != 0) {
                    cam->f9C = base + 90;
                } else {
                    lim = 2500;
                    if (dist > lim) {
                    cam->f9C = base + ((u32)(dist - 2500) >> 6);
                }
                }
                if (cam->f9C < cam->f9E) {
                    cam->f9E = cam->f9E - cam->fA2;
                    if (cam->f9E < cam->f9C) {
                        cam->f9E = cam->f9C;
                    }
                } else if (cam->f9E < cam->f9C) {
                    cam->f9E = cam->f9E + cam->fA2;
                    if (cam->f9E > cam->f9C) {
                        cam->f9E = cam->f9C;
                    }
                }
                step.vx = (cam->f9E * (target.vx - cam->pos[0])) >> 8;
                step.vy = (cam->f9E * (target.vy - cam->pos[1])) >> 8;
                step.vz = (cam->f9E * (target.vz - cam->pos[2])) >> 8;
                cam->pos[0] += step.vx;
                cam->pos[1] += step.vy;
                cam->pos[2] += step.vz;
            }
            if (cfg->f6E != 0) {
                cam->pos[0] -= (cam->mat.m[0][0] * cfg->f6E) >> 16;
                cam->pos[1] -= (cam->mat.m[1][0] * cfg->f6E) >> 16;
                cam->pos[2] -= (cam->mat.m[2][0] * cfg->f6E) >> 16;
            }
            if (cfg->f78 != 0) {
                cam->pos[0] += (cam->mat.m[0][1] * cfg->f78) >> 16;
                cam->pos[1] += (cam->mat.m[1][1] * cfg->f78) >> 16;
                cam->pos[2] += (cam->mat.m[2][1] * cfg->f78) >> 16;
            }
        }
        if (cfg->fF4 != 0) {
            cam->pos[0] -= (cam->mat.m[0][0] * cfg->fF8) >> 12;
            cam->pos[1] -= (cam->mat.m[1][0] * cfg->fF8) >> 12;
            cam->pos[2] -= (cam->mat.m[2][0] * cfg->fF8) >> 12;
        } else if (cfg->f108 != 0) {
            cam->pos[0] -= (cam->mat.m[0][0] * cfg->f10C) >> 12;
            cam->pos[1] -= (cam->mat.m[1][0] * cfg->f10C) >> 12;
            cam->pos[2] -= (cam->mat.m[2][0] * cfg->f10C) >> 12;
        }
        break;
    case 2:
        dir.vx = cam->owner->x - cam->pos[0];
        dir.vy = cam->owner->y - cam->pos[1];
        dir.vz = cam->owner->z - cam->pos[2];
        Math_NormalizeVector(&dir, &dir);
        cam->up[0] = -cam->owner->mat.m[0][1];
        cam->up[1] = -cam->owner->mat.m[1][1];
        cam->up[2] = -cam->owner->mat.m[2][1];
        Math_LookAtMatrix(&dir, cam->up, &cam->mat);
        break;
    case 3:
        dir.vx = cam->owner->x - cam->pos[0];
        dir.vy = cam->owner->y - cam->pos[1];
        dir.vz = cam->owner->z - cam->pos[2];
        Math_NormalizeVector(&dir, &dir);
        cam->up[0] = -cam->mat.m[0][1];
        cam->up[1] = -cam->mat.m[1][1];
        cam->up[2] = -cam->mat.m[2][1];
        Math_LookAtMatrix(&dir, cam->up, &cam->mat);
        break;
    }

    if (D_8005C368 != 320) {
        if (D_8005C368 == 512) {
        D_8005B400.m[0][0] = (cam->mat.m[0][0] * 8) / 5;
        D_8005B400.m[0][1] = (cam->mat.m[1][0] * 8) / 5;
        D_8005B400.m[0][2] = (cam->mat.m[2][0] * 8) / 5;
        }
    } else {
        D_8005B400.m[0][0] = cam->mat.m[0][0];
        D_8005B400.m[0][1] = cam->mat.m[1][0];
        D_8005B400.m[0][2] = cam->mat.m[2][0];
        }
    if (D_8005C372 == 1) {
        D_8005B400.m[1][0] = (cam->mat.m[0][1] << 8) / 240;
        D_8005B400.m[1][1] = (cam->mat.m[1][1] << 8) / 240;
        D_8005B400.m[1][2] = (cam->mat.m[2][1] << 8) / 240;
    } else {
        D_8005B400.m[1][0] = cam->mat.m[0][1];
        D_8005B400.m[1][1] = cam->mat.m[1][1];
        D_8005B400.m[1][2] = cam->mat.m[2][1];
    }
    D_8005B400.m[2][0] = cam->mat.m[0][2];
    D_8005B400.m[2][1] = cam->mat.m[1][2];
    D_8005B400.m[2][2] = cam->mat.m[2][2];
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    SetRotMatrix(&cam->mat);
    SetTransMatrix(&D_8005B400);
    cam->fA6 = 0;
    for (v = D_8004F3C4, i = 0; i < 9; i++, v++) {
        RotTrans(v, &out, &flag);
        bits = out.vx > 0;
        if (out.vy > 0) {
            bits |= 2;
        }
        cam->fA6 |= (out.vz > 0) ? 1 << (bits | 4) : 1 << bits;
    }
}
