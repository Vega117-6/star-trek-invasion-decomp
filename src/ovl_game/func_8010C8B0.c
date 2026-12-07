/** Fx_DrawDebrisModels @ 0x8010C8B0 (GAME.OVL) [confirmed]
 * Called by Game_Main (0x8006CFEC) for each viewport. For each slot of 0x80121178 with life != 0 and model +0x1C
 * != 0: camera-relative position shifted >>2 until |max| <= 0x2000, Math_DotProduct with camera forward axis
 * (shorts at DAT_80058C98+0x5C/0x62/0x68) > 0 (in front of camera), matrix from Math_RotateMatrixYXZ(angles
 * +0x1E..0x22), scaled by life/8 when life < 8, then Model_DrawAt(model, pos+4, matrix, min(-1, short +0xFE), 1,
 * 0, 1). Draws the debris models; the trails are in Fx_UpdateDebris.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

s32 Math_DotProduct(VECTOR *a, VECTOR *b, void *c);
void Math_RotateMatrixYXZ(MATRIX *m, s16 x, s16 y, s16 z);
void Math_SetIdentityMatrix(MATRIX *m);
void Model_DrawAt(s16 model, void *pos, MATRIX *mat, s16 a3, s32 a, s32 b, s32 c);

typedef struct Camera {
    u8 pad0[8];
    s32 pos[3];
    u8 pad14[0x48];
    s16 fx;
    u8 pad5E[4];
    s16 fy;
    u8 pad64[4];
    s16 fz;
} Camera;

typedef struct Debris {
    s16 life;
    s16 pad;
    s32 pos[3];
    u8 padC[0xC];
    s16 model;
    s16 rx, ry, rz;
    u8 pad2[0xFE - 0x24];
    s16 flag;
    u8 pad3[0x114 - 0x100];
} Debris;

extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern Debris *D_80121178;
extern Camera *D_80058C98;


#define ABS(x) __builtin_abs(x)
void Fx_DrawDebrisModels(void) {
    Debris *life;
    s32 i;
    VECTOR d;
    VECTOR f;
    MATRIX m;
    MATRIX *mp;

    life = D_80121178;
    i = 0;
    mp = &m;
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    for (; i < 0x12; i++, life++) {
        if (life->life != 0 && life->model != 0) {
            Camera *cam = D_80058C98;
            s32 a3;
            d.vx = life->pos[0] - cam->pos[0];
            d.vy = life->pos[1] - cam->pos[1];
            d.vz = life->pos[2] - cam->pos[2];
            while ((ABS(d.vx) | ABS(d.vy) | ABS(d.vz)) > 0x2000) {
                d.vx >>= 2;
                d.vy >>= 2;
                d.vz >>= 2;
            }
            f.vx = D_80058C98->fx;
            f.vy = D_80058C98->fy;
            f.vz = D_80058C98->fz;
            if (Math_DotProduct(&d, &f, cam) > 0) {
                Math_SetIdentityMatrix(mp);
                Math_RotateMatrixYXZ(mp, life->rx, life->ry, life->rz);
                if (life->life < 8) {
                    m.m[0][0] = (m.m[0][0] * life->life) >> 3;
                    m.m[0][1] = (m.m[0][1] * life->life) >> 3;
                    m.m[0][2] = (m.m[0][2] * life->life) >> 3;
                    m.m[1][0] = (m.m[1][0] * life->life) >> 3;
                    m.m[1][1] = (m.m[1][1] * life->life) >> 3;
                    m.m[1][2] = (m.m[1][2] * life->life) >> 3;
                    m.m[2][0] = (m.m[2][0] * life->life) >> 3;
                    m.m[2][1] = (m.m[2][1] * life->life) >> 3;
                    m.m[2][2] = (m.m[2][2] * life->life) >> 3;
                }
                a3 = life->flag;
                if (a3 >= 0) a3 = -1;
                Model_DrawAt(life->model, life->pos, &m, a3, 1, 0, 1);
            }
        }
    }
}
