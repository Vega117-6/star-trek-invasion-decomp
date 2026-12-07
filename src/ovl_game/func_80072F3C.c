/** Proj_UpdateClass6 @ 0x80072F3C (GAME.OVL) [confirmed]
 * As Proj_UpdateClass5 on the class 6 list (g8011a4b4): same culling, loads SVECTOR vertices of descriptor +0x6c
 * with indices 0..9 (rtps/rtpt), color in r2[10], draws with Gfx_AddPrimLen prims of 0x8000000 and
 * Fx_DrawScreenLineQuad; same +6 decrement and +0x2c += +0x44 integration.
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
    u8 r3, g3, b3, pad3;
    s16 x3, y3;
} PolyG4;
typedef struct {
    SVECTOR v[10];
    s32 col[2];
    s32 w58;
} ProjModel;
typedef struct Proj {
    u8 active;
    u8 pad1[5];
    s16 life;
    u16 flags;
    u8 pad2[0x18 - 0xA];
    u8 rot[0x14];
    struct { s32 vx, vy, vz; } pos;
    u8 pad3[0x44 - 0x38];
    s32 vel[3];
    u8 pad4[0x60 - 0x50];
    struct Proj *next;
    u8 pad5[0x6C - 0x64];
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
extern void Gfx_AddPrimLen(s32 depth, void *prim, s32 len);
extern s32 Fx_DrawScreenLineQuad(s32 *a, s32 *b, s32 z0, s32 z1, s32 c, s32 bright);
extern void Proj_Kill(Proj *);
extern PolyG4 *D_80056B18;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCC;
extern s32 D_80115E70[6][4];

void Proj_UpdateClass6(Proj *obj) {
    MATRIX m;
    s32 sxy[10];
    s32 col[2];
    s32 flag;
    s32 otz0;
    s32 otz1;
    s32 opz;
    VECTOR *pos;
    ProjModel *model;
    s32 bits;
    s32 shift;
    s32 sh;
    s32 i;
    u8 *rot;
    s32 mask;
    s32 *tri;
    u8 *dst;
    s32 bright;
    s32 depth;
    s32 c;
    PolyG4 *prim;

    if (obj != NULL) {
        do {
            if (obj->active) {
                bright = 0x100;
                if (obj->life < 0x10) bright = obj->life << 4;
                pos = (VECTOR *)&obj->pos;
                rot = obj->rot;
                model = obj->model;
                if (obj->counter[D_80058DCC] != 0) {
                    obj->counter[D_80058DCC]--;
                    goto step;
                }
                bits = obj->pos.vx > g_CurrentCamera->x;
                if (obj->pos.vy > g_CurrentCamera->y) bits |= 2;
                mask = g_CurrentCamera->octMask;
                if (!(obj->pos.vz > g_CurrentCamera->z ? (mask >> (bits | 4)) & 1 : (mask >> bits) & 1)) goto step;

                if ((pos->vx - g_CurrentCamera->x) * g_CurrentCamera->m[0][2]
                    + (pos->vy - g_CurrentCamera->y) * g_CurrentCamera->m[1][2]
                    + (pos->vz - g_CurrentCamera->z) * g_CurrentCamera->m[2][2] < 0) goto step;
                shift = Cam_ObjectViewMatrixNear(pos, rot, &m);
                gte_SetRotMatrix(&m);
                gte_SetTransMatrix(&m);
                if (shift < 0) {
                    obj->counter[D_80058DCC] = 5;
                    goto step;
                }
                gte_ldv0(&model->v[8]);
                gte_rtps();
                gte_stsxy(&sxy[8]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&otz0);
                sh = shift + 2;
                otz0 <<= sh;
                if (otz0 < 0x1F5) goto step;
                gte_ldv3(&model->v[4], &model->v[5], &model->v[9]);
                gte_rtpt();
                gte_stsxy3(&sxy[4], &sxy[5], &sxy[9]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&otz1);
                otz1 <<= sh;
                depth = Fx_DrawScreenLineQuad(&sxy[8], &sxy[9], otz0, otz1, *(s32 *)((u8 *)model + 0x58), bright);
                if (depth == 0) goto step;
                if (otz1 < 0x1F5) goto step;
                gte_ldv3(&model->v[1], &model->v[2], &model->v[3]);
                gte_rtpt();
                gte_stsxy3(&sxy[1], &sxy[2], &sxy[3]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&flag);
                gte_ldv3(&model->v[6], &model->v[7], &model->v[0]);
                gte_rtpt();
                gte_stsxy3(&sxy[6], &sxy[7], &sxy[0]);
                gte_stdp(&flag);
                gte_stflg(&flag);
                gte_stszotz(&flag);
                if (bright == 0x100) {
                    col[0] = model->col[0];
                    col[1] = model->col[1];
                } else {
                    for (i = 0; i < 2; i++) {
                        dst = (u8 *)&col[i];
                        dst[0] = (((CVECTOR *)model->col)[i].r * bright) >> 8;
                        dst[1] = (((CVECTOR *)model->col)[i].g * bright) >> 8;
                        dst[2] = (((CVECTOR *)model->col)[i].b * bright) >> 8;
                        dst[3] = ((CVECTOR *)model->col)[i].cd;
                    }
                }
                tri = D_80115E70[0];
                for (i = 0; i < 6; i++, tri += 4) {
                    gte_ldsxy3(sxy[tri[0]], sxy[tri[1]], sxy[tri[2]]);
                    gte_nclip();
                    gte_stopz(&opz);
                    if (opz > 0) {
                        prim = D_80056B18;
                        *(s32 *)&prim->x0 = sxy[tri[0]];
                        *(s32 *)&prim->x1 = sxy[tri[1]];
                        *(s32 *)&prim->x2 = sxy[tri[3]];
                        *(s32 *)&prim->x3 = sxy[tri[2]];
                        if (i == 0) {
                            *(s32 *)&prim->r3 = *(s32 *)&prim->r2 = *(s32 *)&prim->r1 = *(s32 *)&prim->r0 = col[0];
                        } else if (i == 5) {
                            *(s32 *)&prim->r3 = *(s32 *)&prim->r2 = *(s32 *)&prim->r1 = *(s32 *)&prim->r0 = col[1];
                        } else {
                            *(s32 *)&prim->r1 = *(s32 *)&prim->r0 = col[0];
                            *(s32 *)&prim->r3 = *(s32 *)&prim->r2 = col[1];
                        }
                        Gfx_AddPrimLen(depth, D_80056B18, 0x08000000);
                        D_80056B18++;
                    }
                }
step:
                if (D_80058DCC == 0) {
                    if (--obj->life <= 0) {
                        Proj_Kill(obj);
                    } else {
                        obj->pos.vx += obj->vel[0];
                        obj->pos.vy += obj->vel[1];
                        obj->pos.vz += obj->vel[2];
                    }
                }
            }
            obj = obj->next;
        } while (obj != NULL);
    }
}
