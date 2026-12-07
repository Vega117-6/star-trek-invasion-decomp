/** Projectile_DrawModel @ 0x800D71B8 (GAME.OVL) [confirmed]
 * Only caller is Proj_UpdateClass9; reads 6 vertices from descriptor +0x6C (gte rtpt twice), draws 8 triangles
 * (nclip) with colors descriptor[6..7] scaled by param_2 (0x100 full) plus the glow Fx_DrawScreenLineQuad; jump
 * counter per viewport at +0x70+view*2 (5 if too close).
 */
#include "common.h"

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { u8 r, g, b, cd; } CVECTOR;
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, pad1;
    s16 x1, y1;
    u8 r2, g2, b2, pad2;
    s16 x2, y2;
} PolyG3;
typedef struct {
    SVECTOR v[6];
    s32 col[3];
    s32 w3C;
} ProjModel;
typedef struct {
    u8 pad00[0x18];
    u8 rot[0x14];
    struct { s32 vx, vy, vz; } pos;
    u8 pad38[0x34];
    ProjModel *model;
    s16 counter[2];
} Proj;
typedef struct {
    u8 pad00[0x8];
    s32 x, y, z;
    u8 pad14[0x44];
    s16 m[3][3];
    u8 pad6A[0x3C];
    s16 octMask;
} Camera;

extern s32 Cam_ObjectViewMatrixNear(VECTOR *pos, void *rot, MATRIX *out);
extern void Gfx_AddPrimByDepthLen(s32 depth, void *prim, s32 len);
extern void Fx_DrawScreenLineQuad(s32 *a, s32 *b, s32 z0, s32 z1, s32 c, s32 bright);
extern PolyG3 *D_80056B18;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCC;
extern s32 D_801187BC[8][3];

void Projectile_DrawModel(Proj *obj, s32 bright) {
    MATRIX m;
    s32 sxy[6];
    s32 col[4];
    s32 flag;
    s32 otz0;
    s32 otz1;
    s32 opz;
    VECTOR *pos;
    ProjModel *model;
    s32 bits;
    s32 shift;
    s32 i;
    u8 *rot;
    s32 mask;
    CVECTOR *d;
    s32 *tri;
    u8 *src;
    u8 *dst;

    pos = (VECTOR *)&obj->pos;
    rot = obj->rot;
    model = obj->model;
    if (obj->counter[D_80058DCC] != 0) {
        obj->counter[D_80058DCC]--;
        return;
    }
    bits = obj->pos.vx > g_CurrentCamera->x;
    if (obj->pos.vy > g_CurrentCamera->y) bits |= 2;
    mask = g_CurrentCamera->octMask;
    if (!(obj->pos.vz > g_CurrentCamera->z ? (mask >> (bits | 4)) & 1 : (mask >> bits) & 1)) return;

    if ((pos->vx - g_CurrentCamera->x) * g_CurrentCamera->m[0][2]
        + (pos->vy - g_CurrentCamera->y) * g_CurrentCamera->m[1][2]
        + (pos->vz - g_CurrentCamera->z) * g_CurrentCamera->m[2][2] < 0) return;
    shift = Cam_ObjectViewMatrixNear(pos, rot, &m);
    gte_SetRotMatrix(&m);
    gte_SetTransMatrix(&m);
    if (shift < 0) {
        obj->counter[D_80058DCC] = 5;
        return;
    }
    gte_ldv3(&model->v[2], &model->v[5], &model->v[0]);
    gte_rtpt();
    gte_stsxy3(&sxy[2], &sxy[5], &sxy[0]);
    gte_stdp(&flag);
    gte_stflg(&flag);
    gte_stszotz(&otz0);
    shift += 2;
    otz0 <<= shift;
    if (otz0 < 0x1F5) return;
    gte_ldv3(&model->v[3], &model->v[4], &model->v[1]);
    gte_rtpt();
    gte_stsxy3(&sxy[3], &sxy[4], &sxy[1]);
    gte_stdp(&flag);
    gte_stflg(&flag);
    gte_stszotz(&otz1);
    otz1 <<= shift;
    *(s32 *)&D_80056B18[1].x0 = *(s32 *)&D_80056B18[2].x0 = *(s32 *)&D_80056B18[3].x0 = *(s32 *)&D_80056B18->x0;
    *(s32 *)&D_80056B18[1].x1 = *(s32 *)&D_80056B18[2].x1 = *(s32 *)&D_80056B18[3].x1 = *(s32 *)&D_80056B18->x1;
    tri = D_801187BC[0];
    if (bright == 0x100) {
        col[0] = model->col[0];
        col[1] = model->col[1];
        col[2] = model->col[2];
    } else {
        for (i = 0; i < 3; i++) {
            dst = (u8 *)&col[i];
            dst[0] = (((CVECTOR *)model->col)[i].r * bright) >> 8;
            dst[1] = (((CVECTOR *)model->col)[i].g * bright) >> 8;
            dst[2] = (((CVECTOR *)model->col)[i].b * bright) >> 8;
            dst[3] = ((CVECTOR *)model->col)[i].cd;
        }
    }
    for (i = 0; i < 8; i++, tri += 3) {
        gte_ldsxy3(sxy[tri[0]], sxy[tri[1]], sxy[tri[2]]);
        gte_nclip();
        gte_stopz(&opz);
        if (opz > 0) {
            *(s32 *)&D_80056B18->x0 = sxy[tri[0]];
            *(s32 *)&D_80056B18->x1 = sxy[tri[1]];
            *(s32 *)&D_80056B18->x2 = sxy[tri[2]];
            if (i < 4) {
                *(s32 *)&D_80056B18->r0 = col[0];
            } else {
                *(s32 *)&D_80056B18->r0 = col[1];
            }
            *(s32 *)&D_80056B18->r2 = *(s32 *)&D_80056B18->r1 = col[2];
            Gfx_AddPrimByDepthLen(otz0, D_80056B18, 0x06000000);
            D_80056B18++;
        }
    }
    Fx_DrawScreenLineQuad(&sxy[0], &sxy[1], otz0, otz1, model->w3C, bright);
}
