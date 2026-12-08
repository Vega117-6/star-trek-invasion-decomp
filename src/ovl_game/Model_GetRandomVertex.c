#include "common.h"
/** Model_GetRandomVertex @ 0x80109A30 (GAME.OVL) [confirmed]
 * Called by Player_Update (not by Obj_CloneShip): with xorshift DAT_8005695C picks a part (short count at
 * 0x8005C9C0+type*100, nodes at 0x8005C9C4 stride 0x3C, mesh via +0x2C) and a vertex (short xyz stride 8); zeros
 * if obj+0x160==0.
 */

typedef struct VtxBlock {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} VtxBlock;

typedef struct VtxSet {
    VtxBlock *verts;
    s32 unk4;
    s16 count;
} VtxSet;

typedef struct PartC {
    VtxSet *set;
} PartC;

typedef struct PartB {
    s32 unk0;
    s32 unk4;
    PartC *c;
} PartB;

typedef struct PartA {
    s32 unk0;
    PartB *b;
} PartA;

typedef struct ModelPart {
    u8 unk0[0x2C];
    PartA *a;
    u8 unk30[0xC];
} ModelPart;

typedef struct ModelEntry {
    u8 unk0[0x10];
    s16 partCount;
    u8 unk12[2];
    ModelPart *parts;
    u8 unk18[0x64 - 0x18];
} ModelEntry;

typedef struct Model {
    u8 unk0[0x160];
    s16 entryIndex;
} Model;

extern volatile s32 D_8005695C;
extern ModelEntry D_8005C9B0[];

void Model_GetRandomVertex(Model *model, s32 *out) {
    s16 entryIndex;
    ModelEntry *entry;
    ModelPart *part;
    VtxSet *set;
    VtxBlock *block;
    s32 seed;
    s32 seedA;
    s32 seedB;

    entryIndex = model->entryIndex;
    if (entryIndex == 0) {
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        return;
    }
    entry = &D_8005C9B0[entryIndex];
    seed = D_8005695C;
    seedA = (-seed >> 3) ^ (seed << 5);
    part = &entry->parts[(seedA & 0x7FFFFFFF) % entry->partCount];
    set = part->a->b->c->set;
    seedB = ((s32) -seedA >> 3) ^ (seedA << 5);
    block = &set->verts[(seedB & 0x7FFFFFFF) % set->count];
    out[0] = block->x;
    out[1] = block->y;
    D_8005695C = seedA;
    D_8005695C = seedB;
    out[2] = block->z;
}
