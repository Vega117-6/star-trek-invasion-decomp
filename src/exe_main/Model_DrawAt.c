#include "common.h"
/** Model_DrawAt @ 0x8001B99C (SLUS_009.24) [confirmed]
 * arguments (model index, int pos[3], MATRIX, scale/shift, subdivision flag, semi-transparent flag, forced LOD):
 * same scheme as Obj_DrawModel without an instance, for the parts at 0x8005C9B0+idx*100; 14 callers from EXE, FE
 * and GAME.
 */

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct MeshRefSlot {
    u8 pad0[8];
    void *ref;
} MeshRefSlot;

typedef struct MeshLod {
    s32 count;
    MeshRefSlot *refs;
} MeshLod;

typedef struct SubModel {
    u8 pad0[6];
    s16 radius;
    s32 pos[3];
    u8 pad14[0x14];
    s32 lodCount;
    MeshLod *lods;
    u8 pad30[0xC];
} SubModel;

typedef struct Model {
    u8 pad0[0xC];
    s32 *levels;
    s16 meshCount;
    u8 pad12[2];
    SubModel *subs;
    u8 pad18[0x12];
    s16 radius;
    u8 pad2C[0x38];
} Model;

s32 D_80056958;
s32 D_80056960;
s32 D_80056964;
s32 D_80056984;
s32 D_80056AD0;
s32 D_80056AE0;
s32 D_80056AF0;
s32 D_80056AF8;
extern s32 *D_80058C98;
extern MATRIX D_80059870;
extern VECTOR D_80059890[];
extern MATRIX D_800598A0;
extern MATRIX D_8005B3C0;
extern MATRIX D_8005B400;
extern VECTOR D_8005B420;
extern MATRIX D_8005B430[];
extern MATRIX D_8005B450;
extern Model D_8005C9B0[];

int abs(int);
void ApplyMatrixLV(MATRIX *, void *, VECTOR *);
void Math_ShiftMatrixRot(void *, MATRIX *, s32);
void MulMatrix0(MATRIX *, MATRIX *, MATRIX *);
void SetLightMatrix(MATRIX *);
void SetRotMatrix(MATRIX *);
void SetTransMatrix(MATRIX *);
s32 Model_SelectLod(Model *, s32 *, s32, s32);
s32 Model_IsInView(s32, s32, VECTOR *);
void Model_DrawMesh(void *, void *, s32, s32 *);

s32 Model_DrawAt(s32 type, s32 *pos, void *matrix, s32 shift, s32 subdivEnable, s32 flag, s32 lod) {
    VECTOR v;
    VECTOR v2;
    Model *model;
    s32 lodIndex;
    s32 drawn;
    s32 *camera;
    s32 scale;
    s32 m;
    s32 n;
    s32 r;
    s32 i;
    s32 j;
    s32 depth;
    SubModel *sub;
    MeshLod *e;
    MeshRefSlot *slot;
    s32 dist;

    drawn = 0;
    model = &D_8005C9B0[type];
    if (model->meshCount == 0) {
        return 0;
    }
    camera = D_80058C98;
    v.vx = pos[0] - camera[2];
    v.vy = pos[1] - camera[3];
    v.vz = pos[2] - camera[4];
    D_80056AF0 = 0;
    scale = 0x1068;
    D_80056AF8 = scale;
    if (shift >= 0) {
        v.vx >>= shift;
        v.vy >>= shift;
        v.vz >>= shift;
        D_80056AE0 = shift;
        D_80056AF8 = scale << shift;
    } else {
        D_80056AF0 = abs(shift);
        D_80056AE0 = 0;
        D_80056AF8 = 1;
    }
    m = (abs(v.vx) | abs(v.vy) | abs(v.vz)) >> 14;
    for (n = 0; m != 0; n++) {
        m >>= 1;
    }
    D_80056AE0 += n;
    D_80056AF0 += n;
    v.vx >>= n;
    v.vy >>= n;
    v.vz >>= n;
    ApplyMatrixLV(&D_8005B400, &v, D_80059890);
    D_8005B420.vx = D_80059890[0].vx << D_80056AE0;
    D_8005B420.vy = D_80059890[0].vy << D_80056AE0;
    D_8005B420.vz = D_80059890[0].vz << D_80056AE0;
    if (shift >= 0) {
        r = D_8005C9B0[type].radius << shift;
    } else {
        r = D_8005C9B0[type].radius >> -shift;
    }
    r += r >> 3;
    if (D_8005B420.vz + r < 0) {
        return 0;
    }
    Math_ShiftMatrixRot(matrix, &D_80059870, D_80056AF0);
    MulMatrix0(&D_8005B400, &D_80059870, D_8005B430);
    MulMatrix0(&D_8005B450, matrix, &D_800598A0);
    SetLightMatrix(&D_800598A0);
    if (lod > 0) {
        lodIndex = lod - 1;
    } else {
        lodIndex = Model_SelectLod(model, pos, shift, 0);
        if (shift >= 0) {
            dist = D_80056AD0 >> shift;
        } else {
            dist = D_80056AD0 << abs(shift);
        }
        if (0x64190 < dist) {
            D_80056964 = 0;
            return 0;
        }
    }
    if (flag != 0) {
        D_80056960 = 2;
    }
    sub = model->subs;
    for (i = 0; i < model->meshCount; sub++, i++) {
        D_80056958 = sub->radius;
        ApplyMatrixLV(&D_8005B3C0, sub->pos, &v);
        v.vx += D_80059890[0].vx;
        v.vy += D_80059890[0].vy;
        v.vz += D_80059890[0].vz;
        if (Model_IsInView(sub->radius, shift, &v) == 0 && D_80056984 == 0) {
            continue;
        }
        ApplyMatrixLV(D_8005B430, sub->pos, &v2);
        D_8005B430[0].t[0] = D_80059890[0].vx + v2.vx;
        D_8005B430[0].t[1] = D_80059890[0].vy + v2.vy;
        D_8005B430[0].t[2] = D_80059890[0].vz + v2.vz;
        if (sub->lodCount <= lodIndex) {
            e = &sub->lods[sub->lodCount - 1];
        } else {
            e = &sub->lods[lodIndex];
        }
        slot = e->refs;
        for (j = 0; j < e->count; slot++, j++) {
            SetRotMatrix(D_8005B430);
            SetTransMatrix(D_8005B430);
            if (shift >= 0) {
                depth = D_80056958 << shift;
            } else {
                depth = D_80056958 >> abs(shift);
            }
            if (subdivEnable != 0) {
                if (shift < 7) {
                    if (D_8005B420.vz - depth < D_80056AF8) {
                        Model_DrawMesh(matrix, slot->ref, 1, pos);
                        goto drawn_one;
                    }
                }
            }
            Model_DrawMesh(matrix, slot->ref, 0, pos);
        drawn_one:
            drawn = 1;
        }
    }
    D_80056964 = 0;
    D_80056960 = 0;
    return drawn;
}
