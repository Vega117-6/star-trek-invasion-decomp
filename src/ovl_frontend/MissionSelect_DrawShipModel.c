#include "common.h"
/** MissionSelect_DrawShipModel @ 0x8008C058 (FRONTEND.OVL) [confirmed]
 * Partly read: if model 0x800AF55C is loaded prepares matrices (rotation, scale 0x800AF510, camera) and draws
 * the parts with Gte_TransformVertices and Model_DrawListFT3/FT4/GT3/GT4; called from MissionSelect_Update.
 */

typedef struct Mat { s16 m[3][3]; s16 pad; s32 t[3]; } Mat;
typedef struct Vec { s32 x, y, z, pad; } Vec;

typedef struct MeshObj { s32 *verts; } MeshObj;
typedef struct DrawObj { MeshObj *mesh; s16 pad4; s16 nverts; } DrawObj;
typedef struct LodEntry { u8 pad0[8]; DrawObj *obj; } LodEntry; /* 0xC */
typedef struct Lod { s32 count; LodEntry *entries; } Lod;

typedef struct Part {
    u8 pad0[8];
    Vec pos;
    u8 pad1[0x14];
    Lod *lod;
    u8 pad2[0x0C];
} Part; /* 0x3C */

typedef struct ModelEntry {
    u8 pad0[0x10];
    s16 count;
    u8 pad1[2];
    Part *parts;
    u8 pad2[0x4C];
} ModelEntry; /* 0x64 */

/* mission select screen state */
typedef struct MissionSelect {
    s32 scale;
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    u8 pad10[0x18];
    Vec shipPos;
    u8 pad38[0x14];
    s32 model;
    u8 pad50[0x10];
    s32 mode;
} MissionSelect;

extern MissionSelect D_800AF510;
extern Mat D_8005B400;
extern Mat D_8005B450;
extern ModelEntry D_8005C9B0[];
extern s32 D_800983C0[];
extern s32 D_80098410[];
extern s32 D_80056968;
extern s32 D_8005697C;
extern void *D_80056AE8;
extern void *D_80056AEC;

void ApplyMatrixLV(Mat *m, Vec *in, Vec *out);
void Math_SetIdentityMatrix(Mat *m);
void Math_RotateMatrixYXZ(Mat *m, s32 x, s32 y, s32 z);
void Math_ScaleMatrixRot(Mat *src, Mat *dst, s32 scale);
void MulMatrix0(Mat *a, Mat *b, Mat *out);
void Math_CopyMatrixRot(Mat *src, Mat *dst);
void Math_RotateMatrixZ(Mat *src, Mat *dst, s32 angle);
void SetLightMatrix(Mat *m);
void SetRotMatrix(Mat *m);
void SetTransMatrix(Mat *m);
void Gte_TransformVertices(s32 *verts, void *out, void *outZ, s32 count);
void Model_DrawListFT3(MeshObj *m);
void Model_DrawListFT4(MeshObj *m);
void Model_DrawListGT3(MeshObj *m);
void Model_DrawListGT4(MeshObj *m);

void MissionSelect_DrawShipModel(void) {
    Mat base;
    Mat rot;
    Mat light;
    Vec ofs;
    ModelEntry *e;
    Part *part;
    Lod *lod;
    LodEntry *le;
    s32 i, j;

    if (D_800AF510.model != 0) {
        D_80056968 = 700;
        D_8005697C = 1;
        ApplyMatrixLV(&D_8005B400, &D_800AF510.shipPos, &ofs);
        D_80056AE8 = (void *)0x1F8002A8;
        D_80056AEC = (void *)0x1F800000;
        Math_SetIdentityMatrix(&base);
        Math_RotateMatrixYXZ(&base, D_800AF510.rotX >> 8, D_800AF510.rotY >> 8, D_800AF510.rotZ >> 8);
        Math_ScaleMatrixRot(&base, &base, D_800AF510.scale);
        MulMatrix0(&D_8005B400, &base, &base);
        e = &D_8005C9B0[D_800AF510.model];
        part = e->parts;
        for (i = 0; i < e->count; i++) {
            Math_CopyMatrixRot(&base, &rot);
            Math_RotateMatrixZ(&rot, &rot, D_800983C0[i]);
            ApplyMatrixLV(&rot, &part->pos, (Vec *)D_8005B400.t);
            D_8005B400.t[0] += ofs.x;
            D_8005B400.t[1] += ofs.y;
            D_8005B400.t[2] += ofs.z;
            MulMatrix0(&D_8005B450, &rot, &light);
            SetLightMatrix(&light);
            SetRotMatrix(&rot);
            SetTransMatrix(&D_8005B400);
            lod = part->lod;
            le = lod->entries;
            for (j = 0; j < lod->count; j++, le++) {
                Gte_TransformVertices(le->obj->mesh->verts, D_80056AEC, D_80056AE8, le->obj->nverts);
                Model_DrawListFT3(le->obj->mesh);
                Model_DrawListFT4(le->obj->mesh);
                Model_DrawListGT3(le->obj->mesh);
                Model_DrawListGT4(le->obj->mesh);
            }
            part++;
            if (D_800AF510.mode == 3) {
                D_800983C0[i] += D_80098410[i];
            }
        }
        D_80056968 = 0;
        D_8005697C = 0;
    }
}
