/** Fx_UpdateShipArcs @ 0x8002858C (SLUS_009.24) [confirmed]
 * updates the arcs: only in viewport 0 it decrements duration +0x15E (if !=0) and at 0 returns 1 (otherwise the
 * return value is undefined in the decompile); for each arc with an expired timer, picks two random vertices of
 * a random mesh of the model (table 0x8005C9B0 + model index obj+0x160 * 0x19 words, nodes at stride 0x3C) with
 * Model_GetVertexWorld, brings them to local space (ApplyTransposeMatrixLV) and resets the timer to
 * Math_RandRange(15,60); each frame retransforms the two ends with the matrix and the position obj+0x14
 * (obj+0x20 if flag +0xFC&0x60000, unless cam+0x98==1) and calls Fx_DrawLightningBolt(segments, amplitude,
 * colour, depth 0); callers Player_Update, Borg_UpdateSpinPhase, Borg_UpdateDyingCore.
 */
#include "common.h"

typedef struct {
    u8 pad00[8];
    s16 vertCount;
} ArcMesh;

typedef struct {
    u8 pad00[8];
    ArcMesh **mesh;
} ArcSlot;

typedef struct {
    s32 slotCount;
    ArcSlot *slots;
} ArcSlotList;

typedef struct {
    u8 pad00[8];
    s32 offset[9];
    ArcSlotList *list;
    u8 pad30[0x08];
} ArcSpot;

typedef struct {
    u8 pad00[0x10];
    s16 spotCount;
    u8 pad12[2];
    u8 *spots;
    u8 pad18[0x4C];
} ArcDef;

typedef struct {
    s32 v[4];
} ArcVert;

typedef struct {
    void *model;
    s32 color;
    ArcVert verts[20];
    u16 timers[8];
    u8 pad158[4];
    s16 count;
    s16 timer;
    s16 width;
    s16 height;
} Arcs;

typedef struct {
    u8 pad00[0x0D];
    s8 shift;
    u8 pad0E[6];
    s32 pos[3];
    s32 altPos[3];
    u8 pad2C[0xD0];
    u32 flags;
    u8 pad100[0x60];
    s16 defIndex;
} Ship;

typedef struct {
    u8 pad00[0x98];
    s16 mode;
} Level;

extern s16 D_80058DCC;
extern Level *D_80058C98;
extern ArcDef D_8005C9B0[];

extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Model_GetVertexWorld(void *model, void *mesh, void *spot, s32 idx, void *out, s32 shift);
extern void ApplyTransposeMatrixLV(void *model, void *in, void *out);
extern void ApplyMatrixLV(void *model, void *in, void *out);
extern void Math_CopyVector(void *src, void *dst);
extern void Fx_DrawLightningBolt(void *a, void *b, s32 w, s32 h, s32 col, s32 e);

s32 Fx_UpdateShipArcs(Ship *ship, Arcs *arcs)
{
    s32 i;
    ArcVert *vert;
    s16 *timer;
    ArcDef *def;
    s32 a[3];
    s32 b[3];
    s32 cam[3];

    if (D_80058DCC == 0 && arcs->timer != 0) {
        arcs->timer--;
        if (arcs->timer <= 0) {
            return 1;
        }
    }
    vert = arcs->verts;
    timer = (s16 *)arcs->timers;
    def = &D_8005C9B0[ship->defIndex];
    for (i = 0; i < arcs->count; i++) {
        if (--*timer <= 0) {
            ArcSpot *spot;
            ArcSlotList *list;
            ArcMesh *mesh;
            ArcSlot *slot;
            ArcVert *w;
            s32 r1, r2;

            spot = (ArcSpot *)(def->spots + Math_RandRange(0, def->spotCount - 1) * 60);
            list = spot->list;
            w = (ArcVert *)&spot->offset[0];
            slot = &list->slots[Math_RandRange(0, list->slotCount - 1)];
            mesh = *slot->mesh;
            r1 = Math_RandRange(0, mesh->vertCount - 1);
            r2 = Math_RandRange(0, mesh->vertCount - 1);
            Model_GetVertexWorld(arcs->model, mesh, w, r1, vert, ship->shift);
            ApplyTransposeMatrixLV(arcs->model, vert, vert);
            Model_GetVertexWorld(arcs->model, mesh, w, r2, vert + 1, ship->shift);
            ApplyTransposeMatrixLV(arcs->model, vert + 1, vert + 1);
            *timer = Math_RandRange(15, 60);
        }
        timer++;
        vert += 2;
    }
    if ((ship->flags & 0x60000) && D_80058C98->mode != 1) {
        Math_CopyVector(ship->altPos, cam);
    } else {
        Math_CopyVector(ship->pos, cam);
    }
    vert = arcs->verts;
    for (i = 0; i < arcs->count; i++) {
        ApplyMatrixLV(arcs->model, vert, a);
        a[0] += cam[0];
        a[1] += cam[1];
        a[2] += cam[2];
        vert++;
        ApplyMatrixLV(arcs->model, vert, b);
        b[0] += cam[0];
        b[1] += cam[1];
        b[2] += cam[2];
        Fx_DrawLightningBolt(a, b, arcs->width, arcs->height, arcs->color, 0);
        vert++;
    }
    return 0;
}
