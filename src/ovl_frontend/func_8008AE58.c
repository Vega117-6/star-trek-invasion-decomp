/** StarMap_DrawMissionRegions @ 0x8008AE58 (FRONTEND.OVL) [confirmed]
 * Partly read: Color_StepFade of the colors, rotation and light matrices; for 35 regions (14 if difficulty
 * option +4 is 0) transforms the vertices and draws outlines and fills (StarMap_DrawRegionOutline/Fill),
 * distinguishing selected / completed (Campaign_IsMissionCompleted) / locked.
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz;
    s32 pad;
} VECTOR;

typedef struct {
    s32 *verts;
    s16 pad;
    s16 count;
} RegionMesh;

typedef struct {
    s32 pad[2];
    RegionMesh *mesh;
} RegionPart;

typedef struct {
    s32 count;
    RegionPart *parts;
} RegionList;

typedef struct {
    s8 pad0[8];
    VECTOR pos;
    s8 pad1[0x2C - 0x18];
    RegionList *list;
    s8 pad2[0x3C - 0x30];
} Region;

typedef struct {
    s8 pad0[0x14];
    Region *regions;
    s8 pad1[0x64 - 0x18];
} Campaign;

typedef struct {
    s8 pad[4];
    s8 extended;
} GameMode;

typedef struct {
    s32 current;
    s8 pad0[0x35C8 - 4];
    s32 rotX;
    s32 rotY;
    s32 rotZ;
    VECTOR pos;
    s8 pad1[0x35E8 - 0x35E4];
    s32 campaign;
    s8 pad2[0x3678 - 0x35EC];
    s32 fade[6];
    s32 fade2[6];
} StarMapState;

extern StarMapState D_800ABF4C;
extern GameMode *D_800AAA28;
extern MATRIX D_8005B400;
extern MATRIX D_8005B450;
extern s32 D_80059AD8[];
extern s32 D_8005AB70[];
extern s32 *D_80056AEC;
extern s32 *D_80056AE8;
extern Campaign D_8005C9B0[];
extern s32 D_800983B8;

void Color_StepFade(s32 *c);
void Math_SetIdentityMatrix(MATRIX *m);
void Math_RotateMatrixYXZ(MATRIX *m, s32 x, s32 y, s32 z);
void MulMatrix0(MATRIX *a, MATRIX *b, MATRIX *c);
void ApplyMatrixLV(MATRIX *m, VECTOR *v, VECTOR *out);
void SetLightMatrix(MATRIX *m);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Gte_TransformVertices(s32 v, s32 *a, s32 *b, s32 n);
void StarMap_DrawRegionOutline(s32 *a, s32 *v, s32 i);
void StarMap_DrawRegionFill(s32 *a, s32 *v, s32 color, s32 mode);
s32 Campaign_IsMissionCompleted(s32 i);

void StarMap_DrawMissionRegions(void)
{
    VECTOR trans;
    MATRIX rot;
    MATRIX light;
    MATRIX m;
    s32 count;
    s32 i, j;
    Region *region;
    RegionList *list;
    RegionPart *part;
    s32 color;
    s32 current;
    Campaign *campaign;

    Color_StepFade(D_800ABF4C.fade);
    Color_StepFade(D_800ABF4C.fade2);
    Math_SetIdentityMatrix(&m);
    Math_RotateMatrixYXZ(&m, D_800ABF4C.rotX >> 8, D_800ABF4C.rotY >> 8, D_800ABF4C.rotZ >> 8);
    MulMatrix0(&D_8005B400, &m, &rot);
    ApplyMatrixLV(&D_8005B400, &D_800ABF4C.pos, &trans);
    MulMatrix0(&D_8005B450, &m, &light);
    SetLightMatrix(&light);
    D_80056AEC = D_80059AD8;
    D_80056AE8 = D_8005AB70;
    campaign = &D_8005C9B0[D_800ABF4C.campaign];
    count = 35;
    if (D_800AAA28->extended == 0) {
        count = 14;
    }
    region = campaign->regions;
    for (i = 0; i < count; i++, region++) {
        ApplyMatrixLV(&rot, &region->pos, (VECTOR *)D_8005B400.t);
        D_8005B400.t[0] += trans.vx;
        D_8005B400.t[1] += trans.vy;
        D_8005B400.t[2] += trans.vz;
        SetRotMatrix(&rot);
        SetTransMatrix(&D_8005B400);
        list = region->list;
        part = list->parts;
        for (j = 0; j < list->count; j++, part++) {
            Gte_TransformVertices(*part->mesh->verts, D_80056AEC, D_80056AE8, part->mesh->count);
            StarMap_DrawRegionOutline(D_80056AEC, part->mesh->verts, i);
            if (((StarMapState *)&D_800ABF4C.current)->rotX) {}
            color = (D_800ABF4C.fade[0] >> 9) + ((D_800ABF4C.fade[1] >> 9) << 8) + ((D_800ABF4C.fade[2] >> 9) << 16);
            if (i == D_800ABF4C.current) {
                StarMap_DrawRegionFill(D_80056AEC, part->mesh->verts, color, 1);
                StarMap_DrawRegionFill(D_80056AEC, part->mesh->verts, color, 1);
            } else if (Campaign_IsMissionCompleted(i)) {
                StarMap_DrawRegionFill(D_80056AEC, part->mesh->verts, D_800983B8, 2);
            }
        }
    }
}
