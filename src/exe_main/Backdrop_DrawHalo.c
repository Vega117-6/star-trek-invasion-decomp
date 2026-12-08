#include "common.h"
/** Backdrop_DrawHalo @ 0x800324DC (SLUS_009.24) [confirmed]
 * Mechanics verified: param_1=background object (pos +0x14/18/1C, Y column +0x10E/114/11A), param_2=local
 * vertices, param_3=primitives from Fx_AllocPolyG4Pairs, param_4=scale (0x100=none). Builds a base facing the
 * camera (normalised object-to-camera direction + cross products; column 0 does not appear in the decompile),
 * Math_ShiftMatrixRot with 0x80056AF0, MulMatrix0 with 0x8005B400, Math_ScaleMatrixRot if param_4!=0x100;
 * Gte_TransformVertices (0x17 groups = 69 vertices, 66 used) output to scratchpad 0x1F800000 (SXY) and
 * 0x1F8002A8 (SZ); then fills 32 POLY_G4 (stride 0x24, +0x480 if 0x800569BC is odd) with vertices i, i+1 (ring
 * 0..32) and 0x21+i, 0x21+i+1 (ring 33..65), added with AddPrim to OT+0x303C. Positions from the GTE. Confirmed
 * caller in MISS1: Backdrop_Draw (GAME 0x8008ABDC, jal to 0x8008AD20). The two rings come from 0x800661D8 or
 * 0x800663E8, tables prepared by Frontend_BuildRingTables.
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;

typedef struct {
    u32 tag;
    u32 rgb0;
    s32 xy0;
    u32 rgb1;
    s32 xy1;
    u32 rgb2;
    s32 xy2;
    u32 rgb3;
    s32 xy3;
} POLY_G4;

typedef struct {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad1[0x10C - 0x20];
    MATRIX rot;
} Backdrop;

typedef struct {
    u8 pad[8];
    s32 pos[3];
} Camera;

extern Camera *D_80058C98;
extern void *D_80056AE8;
extern s32 *D_80056AEC;
extern s32 D_80056AF0;
extern MATRIX D_8005B400;
extern s32 D_800569BC;
extern u8 *D_80056B1C;

void Math_NormalizeVector(VECTOR *, VECTOR *);
void OuterProduct12(VECTOR *, VECTOR *, VECTOR *);
void Math_ShiftMatrixRot(MATRIX *, MATRIX *, s32);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void Math_ScaleMatrixRot(MATRIX *, MATRIX *, s32);
void SetRotMatrix(MATRIX *);
void Gte_TransformVertices(void *, s32 *, void *, s32);
void AddPrim(void *, void *);

void Backdrop_DrawHalo(Backdrop *obj, void *verts, POLY_G4 *prims, s32 scale)
{
    MATRIX m;
    MATRIX rot;
    VECTOR dir;
    VECTOR up;
    VECTOR side;
    s32 *inner;
    s32 *outer;
    s32 i;

    dir.vx = D_80058C98->pos[0] - obj->pos[0];
    dir.vy = D_80058C98->pos[1] - obj->pos[1];
    D_80056AE8 = (void *)0x1F8002A8;
    D_80056AEC = (s32 *)0x1F800000;
    dir.vz = D_80058C98->pos[2] - obj->pos[2];
    Math_NormalizeVector(&dir, &dir);
    up.vx = obj->rot.m[0][1];
    up.vy = obj->rot.m[1][1];
    up.vz = obj->rot.m[2][1];
    OuterProduct12(&dir, &up, &side);
    Math_NormalizeVector(&side, &side);
    OuterProduct12(&dir, &side, &up);
    Math_NormalizeVector(&up, &up);
    m.m[0][0] = side.vx;
    m.m[1][0] = side.vy;
    m.m[2][0] = side.vz;
    m.m[0][1] = up.vx;
    m.m[1][1] = up.vy;
    m.m[2][1] = up.vz;
    m.m[0][2] = dir.vx;
    m.m[1][2] = dir.vy;
    m.m[2][2] = dir.vz;
    Math_ShiftMatrixRot(&m, &m, D_80056AF0);
    MulMatrix0(&D_8005B400, &m, &rot);
    if (scale != 0x100) {
        Math_ScaleMatrixRot(&rot, &rot, scale);
    }
    SetRotMatrix(&rot);
    Gte_TransformVertices(verts, D_80056AEC, D_80056AE8, 0x17);
    inner = D_80056AEC;
    outer = inner + 33;
    if (D_800569BC & 1) {
        prims += 32;
    }
    for (i = 0; i < 32; i++) {
        *(s32 *)((u8 *)prims + 8) = *inner;
        *(s32 *)((u8 *)prims + 0x10) = *(inner + 1);
        *(s32 *)((u8 *)prims + 0x18) = *outer;
        *(s32 *)((u8 *)prims + 0x20) = *(outer + 1);
        AddPrim(D_80056B1C + 0x303C, prims);
        prims++;
        inner++;
        outer++;
    }
}
