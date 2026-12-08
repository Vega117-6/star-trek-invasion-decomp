#include "common.h"
/** Debris_DrawChunk @ 0x80087CA8 (GAME.OVL) [confirmed]
 * Verified: Obj_DrawModel, then (only if the visibility flag of the current viewport obj+DAT_80058dcc+10 is on)
 * scans the seam list from +0x54 (linked by seam+0x58): state 0/1 -> Fx_DrawSeamStrip(0)+Fx_DrawSeamDoubleStrip
 * (not if DAT_80058dca==2), state 2 -> Fx_DrawSeamStrip(jitter)+double; then sparks: state 0 = Fx_EmitSeamSparks
 * for both cursors + one random, state 1 = random, state 2 = with prob. 1/4 one Fx_EmitSeamSparks per vertex;
 * finally for each break edge (+0x64 entries, flag +0x6C) with prob. 1/3 Fx_EmitWreckEdgeSparks. Installed in
 * +0x40 by Ship_BreakApart (r.128). Sparks are born inside the draw, so in split screen they are generated per
 * viewport
 */

#define NULL ((void *)0)

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} MeshVertex;

typedef struct {
    s32 count;
    MeshVertex *vertices;
} SeamMesh;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad06;
    s32 unk08;
    SeamMesh *mesh;
    s32 unk10;
    s16 unk14;
    s16 index;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} SeamEnd;

typedef struct Seam {
    s16 type;
    s16 pad02;
    SeamEnd ends[2];
    u8 pad4C[0xC];
    struct Seam *next;
} Seam;

typedef struct {
    u8 pad00[0xC];
    u8 *edges;
} WreckModel;

typedef struct {
    WreckModel *model;
    u8 pad04[0x60];
} WreckType;

typedef struct {
    u8 pad00[0xA];
    u8 visible[0x4A];
    Seam *seams;
    u8 pad58[0xC];
    s32 edgeCount;
    s32 *edgeIndices;
    s32 *edgeActive;
    u8 pad70[0xF0];
    s16 wreckType;
} Debris;

extern s16 D_80058DCC;
extern s16 D_80058DCA;
extern WreckType D_8005CA10[];

void Obj_DrawModel(Debris *obj);
void Fx_DrawSeamStrip(Seam *seam, s32 flag);
void Fx_DrawSeamDoubleStrip(Seam *seam);
void Fx_EmitSeamSparks(SeamEnd *end);
void Fx_EmitSeamRandomSpark(Seam *seam);
s32 Math_RandRange(s32 lo, s32 hi);
void Fx_EmitWreckEdgeSparks(Debris *obj, void *edge);

void Debris_DrawChunk(Debris *obj)
{
    SeamEnd local;
    Seam *seam;
    s32 i;

    Obj_DrawModel(obj);
    if (obj->visible[D_80058DCC] == 0) {
        return;
    }
    if (obj->seams != NULL) {
        for (seam = obj->seams; seam != NULL; seam = seam->next) {
            switch (seam->type) {
            case 0:
                Fx_DrawSeamStrip(seam, 0);
                if (D_80058DCA != 2) {
                    Fx_DrawSeamDoubleStrip(seam);
                }
                break;
            case 1:
                Fx_DrawSeamStrip(seam, 0);
                if (D_80058DCA != 2) {
                    Fx_DrawSeamDoubleStrip(seam);
                }
                break;
            case 2:
                Fx_DrawSeamStrip(seam, 1);
                if (D_80058DCA != 2) {
                    Fx_DrawSeamDoubleStrip(seam);
                }
                break;
            }
        }
        for (seam = obj->seams; seam != NULL; seam = seam->next) {
            switch (seam->type) {
            case 0:
                Fx_EmitSeamSparks(&seam->ends[0]);
                Fx_EmitSeamSparks(&seam->ends[1]);
            case 1:
                Fx_EmitSeamRandomSpark(seam);
                break;
            case 2:
                local.unk10 = seam->ends[0].unk10;
                local.mesh = seam->ends[0].mesh;
                if (Math_RandRange(0, 3) == 0) {
                    for (i = 0; i < seam->ends[0].mesh->count; i++) {
                        local.x = seam->ends[0].mesh->vertices[i].x;
                        local.y = seam->ends[0].mesh->vertices[i].y;
                        local.z = seam->ends[0].mesh->vertices[i].z;
                        local.index = i;
                        Fx_EmitSeamSparks(&local);
                    }
                }
                break;
            }
        }
    }
    for (i = 0; i < obj->edgeCount; i++) {
        if (obj->edgeActive[i] != 0 && Math_RandRange(0, 2) == 0) {
            Fx_EmitWreckEdgeSparks(obj, D_8005CA10[obj->wreckType].model->edges + obj->edgeIndices[i] * 28);
        }
    }
}
