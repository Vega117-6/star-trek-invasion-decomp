#include "common.h"
/** Model_FreeSlot @ 0x8002AB1C (SLUS_009.24) [confirmed]
 * If the slot's in-use flag (+0x58, 0x8005CA08) is 1, clears it and frees: Trk_FreeModel, blocks at
 * +0x08/0x0C/0x38/0x3C/0x5C, tables +0x4C/+0x4A/+0x50/+0x60, meshes (count +0x12, array +0x18 stride 0x30,
 * zeroing collisions +0x2C shared with other meshes or slots), parts (count +0x10, array +0x14 stride 0x3C via
 * Model_FreePart) and collision +0x1C. Finally Model_ClearSlot.
 */

typedef struct ModelMesh {
    u8 pad0[0x2C];
    s32 key;
} ModelMesh;

typedef struct ModelSub {
    u8 pad0[4];
    void *data4;
    void *data8;
    void *dataC;
    void *data10;
    u8 pad14[8];
} ModelSub;

typedef struct ModelTable {
    u8 pad0[4];
    void *buf4;
    s32 count;
    ModelSub *subs;
} ModelTable;

typedef struct ModelGroup {
    s32 count;
    void *data;
} ModelGroup;

typedef struct ModelSlot {
    u8 pad0[8];
    void *buf8;
    void *bufC;
    s16 numParts;
    s16 numMeshes;
    u8 *parts;
    ModelMesh *meshes;
    void *coll;
    void *buf20;
    u8 pad24[0x14];
    void *buf38;
    void *buf3C;
    s16 numGroups;
    s16 numBlocks;
    u8 pad44[8];
    ModelGroup *groups;
    void *blocks;
    u8 pad54[4];
    s16 active;
    u8 pad5A[2];
    void *buf5C;
    ModelTable *table;
} ModelSlot;

extern ModelSlot D_8005C9B0[];
s32 D_800569EC;

void Mem_Free(void *);
void Model_ClearSlot(void *);
void Model_FreeMesh(void *, s32);
void Model_FreePart(void *);
void Trk_FreeColl(void *);
void Trk_FreeEngineMeshes(void *);

void Model_FreeSlot(s32 index) {
    ModelSlot *slot;
    s32 i, j, k, n, cnt;
    ModelGroup *g;
    u8 *part;
    ModelMesh *m;

    slot = &D_8005C9B0[index];
    if (slot->active != 0) {
        slot->active = 0;
        Trk_FreeEngineMeshes(slot);
        if (slot->buf8 != 0) {
            Mem_Free(slot->buf8);
            slot->buf8 = 0;
        }
        if (slot->bufC != 0) {
            Mem_Free(slot->bufC);
            slot->bufC = 0;
        }
        if (slot->buf38 != 0) {
            Mem_Free(slot->buf38);
            slot->buf38 = 0;
        }
        if (slot->buf3C != 0) {
            Mem_Free(slot->buf3C);
            slot->buf3C = 0;
        }
        if (slot->buf5C != 0) {
            Mem_Free(slot->buf5C);
            slot->buf5C = 0;
        }
        if (slot->numGroups != 0) {
            g = slot->groups;
            for (i = 0; i < slot->numGroups; i++) {
                cnt = g->count;
                for (n = 0; n < cnt; n++) {
                }
                Mem_Free(g->data);
                g++;
            }
            Mem_Free(slot->groups);
            slot->numGroups = 0;
        }
        if (slot->numBlocks != 0) {
            Mem_Free(slot->blocks);
            slot->numBlocks = 0;
        }
        if (slot->buf20 != 0) {
            Mem_Free(slot->buf20);
            slot->buf20 = 0;
        }
        if (slot->table != 0) {
            for (i = 0; i < slot->table->count; i++) {
                Mem_Free(slot->table->subs[i].data4);
                Mem_Free(slot->table->subs[i].data8);
                Mem_Free(slot->table->subs[i].dataC);
                Mem_Free(slot->table->subs[i].data10);
            }
            Mem_Free(slot->table->buf4);
            Mem_Free(slot->table->subs);
            Mem_Free(slot->table);
            slot->table = 0;
        }
        if (slot->numMeshes != 0) {
            for (n = 0; n < slot->numMeshes; n++) {
                m = &slot->meshes[n];
                for (j = n + 1; j < slot->numMeshes; j++) {
                    if (slot->meshes[j].key == m->key) {
                        slot->meshes[j].key = 0;
                    }
                }
                for (j = index + 1; j < D_800569EC; j++) {
                    for (k = 0; k < D_8005C9B0[j].numMeshes; k++) {
                        if (D_8005C9B0[j].meshes[k].key == m->key) {
                            D_8005C9B0[j].meshes[k].key = 0;
                        }
                    }
                }
                Model_FreeMesh(m, 1);
            }
            Mem_Free(slot->meshes);
            slot->meshes = 0;
        }
        if (slot->numParts != 0) {
            part = slot->parts;
            for (n = 0; n < slot->numParts; n++) {
                Model_FreePart(part);
                part += 0x3C;
            }
            Mem_Free(slot->parts);
            slot->numParts = 0;
        }
        if (slot->coll != 0) {
            Trk_FreeColl(slot->coll);
            slot->coll = 0;
        }
        Model_ClearSlot(slot);
    }
}
