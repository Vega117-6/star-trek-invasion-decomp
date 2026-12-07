/** Flash_DrawAll @ 0x800D9240 (GAME.OVL) [confirmed]
 * For the 16 active entries: (only DAT_80058dcc==0) frame+1, scale = start + (end-start)*f/16, color lerp byte
 * by byte /16, angle += speed &0xfff; lifetime 16 frames (f>=16 zeroes the entry). Matrix facing the camera:
 * camera-to-object direction (DAT_80058c98+8..0x10) -> Math_MatrixFromDirection, Math_RotateMatrixZ(angle),
 * Cam_ObjectViewMatrix, 9 components scaled by scale>>12. Projects with GTE (RotTransPers on the center
 * DAT_80118820 + 5x RotTransPers3 on the 15 star vertices from Flash_Init) and emits 15 semi-transparent POLY_G3
 * (word 0x32000000 = code 0x32, tag 6 words, stride 0x1c): black center (color 0) and two consecutive vertices
 * at the current color; Gfx_AddPrimByDepth with average depth. Semi-transparent star flash without texture.
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct {
    u32 tag;
    u32 rgb0;
    s32 xy0;
    u32 rgb1;
    s32 xy1;
    u32 rgb2;
    s32 xy2;
} PolyG3;
typedef struct { PolyG3 p[3]; } FlashPrim;
typedef struct {
    s32 active;
    s32 scale0;
    s32 scale1;
    s32 scale;
    s32 timer;
    s32 angle;
    s32 angleSpeed;
    s32 pos[4];
    u8 col0[4];
    u8 col1[4];
    union { u8 c[4]; u32 w; } col;
} Flash;
typedef struct { u8 pad[8]; s32 pos[3]; } Camera;

extern void Math_NormalizeVector(s32 *in, s32 *out);
extern void Math_MatrixFromDirection(MATRIX *m, s32 *dir);
extern void Math_RotateMatrixZ(MATRIX *in, MATRIX *out, s32 z);
extern s32 Cam_ObjectViewMatrix(s32 *pos, MATRIX *in, MATRIX *out);
extern s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
extern s32 RotTransPers3(SVECTOR *v0, SVECTOR *v1, SVECTOR *v2, s32 *sxy0, s32 *sxy1, s32 *sxy2, s32 *p, s32 *flag);
extern void Gfx_AddPrimByDepth(s32 z, void *prim);
extern FlashPrim *D_80056B18;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCC;
extern SVECTOR D_80118820;
extern Flash *D_8011DE6C;
extern SVECTOR D_8011DE78[];

void Flash_DrawAll(void) {
    MATRIX m;
    MATRIX rz;
    s32 dir[4];
    MATRIX rd;
    s32 center;
    s32 flag;
    s32 i;
    Flash *f;
    SVECTOR *v;
    FlashPrim *p;
    s32 shift;
    s32 z;
    s32 j;

    f = D_8011DE6C;
    for (i = 0; i < 16; i++, f++) {
        if (f->active == 0) {
            continue;
        }
        if (D_80058DCC == 0) {
            f->timer++;
            f->scale = f->scale0 + (f->scale1 - f->scale0) * f->timer / 16;
            f->col.c[0] = f->col0[0] + (f->col1[0] - f->col0[0]) * f->timer / 16;
            f->col.c[1] = f->col0[1] + (f->col1[1] - f->col0[1]) * f->timer / 16;
            f->col.c[2] = f->col0[2] + (f->col1[2] - f->col0[2]) * f->timer / 16;
            f->angle = (f->angle + f->angleSpeed) & 0xFFF;
        }
        if (f->timer < 16) {
        dir[0] = g_CurrentCamera->pos[0] - f->pos[0];
        dir[1] = g_CurrentCamera->pos[1] - f->pos[1];
        dir[2] = g_CurrentCamera->pos[2] - f->pos[2];
        Math_NormalizeVector(dir, dir);
        Math_MatrixFromDirection(&rd, dir);
        Math_RotateMatrixZ(&rd, &rz, f->angle);
        shift = Cam_ObjectViewMatrix(f->pos, &rz, &m);
        if (shift < 0) {
            continue;
        }
        m.m[0][0] = m.m[0][0] * f->scale >> 12;
        m.m[0][1] = m.m[0][1] * f->scale >> 12;
        m.m[0][2] = m.m[0][2] * f->scale >> 12;
        m.m[1][0] = m.m[1][0] * f->scale >> 12;
        m.m[1][1] = m.m[1][1] * f->scale >> 12;
        m.m[1][2] = m.m[1][2] * f->scale >> 12;
        m.m[2][0] = m.m[2][0] * f->scale >> 12;
        m.m[2][1] = m.m[2][1] * f->scale >> 12;
        m.m[2][2] = m.m[2][2] * f->scale >> 12;
        gte_SetRotMatrix(&m);
        gte_SetTransMatrix(&m);
        v = D_8011DE78;
        p = D_80056B18;
        z = 0;
        RotTransPers(&D_80118820, &center, &flag, &flag);
        for (j = 0; j < 5; j++, v += 3, p++) {
            p->p[0].xy1 = center;
            p->p[1].xy1 = center;
            p->p[2].xy1 = center;
            z += RotTransPers3(&v[0], &v[1], &v[2], &p->p[0].xy0, &p->p[1].xy0, &p->p[2].xy0, &flag, &flag) << (shift + 2);
        }
        if (z <= 0) {
            continue;
        }
        z /= 5;
        z <<= shift + 2;
        p = D_80056B18;
        for (j = 0; j < 5; j++, p++) {
            *((u8 *)&p->p[0].tag + 3) = 6;
            *((u8 *)&p->p[0].rgb0 + 3) = 0x30;
            *((u8 *)&p->p[1].tag + 3) = 6;
            *((u8 *)&p->p[1].rgb0 + 3) = 0x30;
            *((u8 *)&p->p[2].tag + 3) = 6;
            *((u8 *)&p->p[2].rgb0 + 3) = 0x30;
            p->p[0].xy2 = p->p[1].xy0;
            p->p[0].xy2 = p->p[1].xy0;
            p->p[1].xy2 = p->p[2].xy0;
            p->p[1].xy2 = p->p[2].xy0;
            p->p[2].xy2 = p[1].p[0].xy0;
            p->p[2].xy2 = p[1].p[0].xy0;
            p->p[0].rgb1 = f->col.w;
            p->p[0].rgb0 = 0x32000000;
            p->p[0].rgb2 = 0;
            p->p[1].rgb1 = f->col.w;
            p->p[1].rgb0 = 0x32000000;
            p->p[1].rgb2 = 0;
            p->p[2].rgb1 = f->col.w;
            p->p[2].rgb0 = 0x32000000;
            p->p[2].rgb2 = 0;
            Gfx_AddPrimByDepth(z, &p->p[0]);
            Gfx_AddPrimByDepth(z, &p->p[1]);
            Gfx_AddPrimByDepth(z, &p->p[2]);
        }
        p = D_80056B18;
        *(s32 *)((u8 *)p + 0x1A0) = *(s32 *)((u8 *)p + 8);
        *(s32 *)((u8 *)p + 0x1A0) = *(s32 *)((u8 *)p + 8);
        D_80056B18 = p + 5;
        } else {
            f->active = 0;
        }
    }
}
