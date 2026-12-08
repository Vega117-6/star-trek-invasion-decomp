#include "common.h"
/** Obj_SetupEngineMeshes @ 0x80038D8C (SLUS_009.24) [confirmed]
 * Writes the class byte +0x2D (table *0x8011C2FC, stride 0x44) into state+0x6E and into mesh+0x48 of each part
 * with +0x38, and zeroes field +2 of the primitives if obj+0xD<=0. Called from LoadScreen_Start and
 * Mission_SpawnShip.
 */

typedef struct Face { s16 pad0; s16 flag; u8 pad[0x18]; } Face;      /* 0x1C */
typedef struct Quad { s16 pad0; s16 flag; u8 pad[0x20]; } Quad;      /* 0x24 */
typedef struct Mesh {
    u8 pad0[4]; s16 faceCount; s16 quadCount; u8 pad8[8];
    Face *faces; Quad *quads; u8 pad18[0x30]; s16 color;
} Mesh;
typedef struct Part { u8 pad0[0x38]; Mesh *mesh; u8 pad3c[0]; } Part;
typedef struct PartSet { u8 pad0[0x10]; s16 partCount; s16 pad12; Part *parts; u8 pad18[0x4C]; } PartSet; /* 0x64 */
typedef struct ShipType { u8 pad0[0x2D]; u8 color; u8 pad2e[8]; s16 value; u8 pad38[0xC]; } ShipType; /* 0x44 */
typedef struct ModelInfo { u8 pad0[0x1A]; u8 type; } ModelInfo;
typedef struct Model { s32 value; u8 pad4[0x4C]; ModelInfo *info; u8 pad54[0x1A]; s16 color; } Model;
typedef struct Obj { Model *model; u8 pad4[9]; s8 lod; u8 pad[0x160 - 0xE]; s16 partSet; } Obj;

typedef struct PartE { u8 pad0[0x38]; Mesh *mesh; } PartE;

s32 D_80056A90;
extern s16 D_80058DF8;
extern PartSet D_8005C9B0[];
extern s32 g_ShipTypes;

void Obj_SetupEngineMeshes(Obj *obj) {

    PartSet *set;
    Model *model;
    ShipType *type;
    Mesh *mesh;
    Mesh *m;
    u8 *part;
    Face *face;
    Quad *quad;
    s32 color;
    s32 i;
    s32 j;

    model = obj->model;
    set = &D_8005C9B0[obj->partSet];
    if (model != NULL) {
        if (D_80058DF8 != 0) {
            color = D_80056A90;
        } else {
            type = (ShipType *)(model->info->type * 0x44 + g_ShipTypes);
            color = type->color;
            model->value = type->value;
        }
        obj->model->color = color;
        part = (u8 *)set->parts;
        for (i = 0; i < set->partCount; i++) {
            mesh = *(Mesh **)(part + 0x38);
            if (mesh != NULL) {
                m = mesh;
                mesh->color = color;
                if (obj->lod <= 0) {
                    face = m->faces;
                    for (j = 0; j < m->faceCount; j++) {
                        face->flag = 0;
                        face++;
                    }
                    quad = m->quads;
                    for (j = 0; j < m->quadCount; j++) {
                        quad->flag = 0;
                        quad++;
                    }
                }
            }
            part += 0x3C;
        }
        D_80056A90 = 0;
    }
}
