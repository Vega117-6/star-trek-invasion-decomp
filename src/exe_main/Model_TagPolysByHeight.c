#include "common.h"
/** Model_TagPolysByHeight @ 0x80039690 (SLUS_009.24) [confirmed]
 * Verified: writes into halfword 0 of each primitive (lists +0x10, +0x14, +0xC) a band 0..3 from the vertex Y
 * against -77% and +80% of the slot+0x28 radius; part 9 -> 4, part 17 -> 5; then mesh+0x2C/+0x38=0x238C and
 * +0x3C/+0x40=0x64C000. Called from Shield_ActivateDome and Shield_ActivateDomeScaled.
 */

typedef struct PolyA { s16 tag; s16 pad; u16 idx; u8 pad2[0x16]; } PolyA; /* 0x1C */
typedef struct PolyB { s16 tag; s16 pad; u16 idx; u8 pad2[0x1E]; } PolyB; /* 0x24 */
typedef struct PolyC { s16 tag; s16 pad; u16 idx; u8 pad2[0x12]; } PolyC; /* 0x18 */
typedef struct Vert { s16 a; s16 b; s16 y; s16 c; } Vert;

typedef struct Mesh {
    u8 pad0[2];
    s16 countC;
    s16 countA;
    s16 countB;
    Vert *verts;
    PolyC *polysC;
    PolyA *polysA;
    PolyB *polysB;
    u8 pad2[0x14];
    s32 f2C;
    u8 pad3[8];
    s32 f38;
    s32 f3C;
    s32 f40;
} Mesh;

typedef struct Part {
    u8 pad0[8];
    s32 px;
    s32 py;
    s32 pz;
    u8 pad1[0x24];
    Mesh *mesh;
} Part; /* 0x3C */

typedef struct ModelEntry {
    u8 pad0[0x10];
    s16 count;
    u8 pad1[2];
    Part *parts;
    u8 pad2[0x10];
    s16 height;
    u8 pad3[0x3A];
} ModelEntry; /* 0x64 */

typedef struct Model { u8 pad[0x160]; s16 index; } Model;

extern ModelEntry D_8005C9B0[];
volatile s32 D_80056BD0;
volatile s32 D_80056BD4;
volatile s32 D_80056BD8;
void Model_TagPolysByHeight(Model *model) {
    ModelEntry *e;
    Part *part;
    Mesh *mesh;
    s32 low, high, i, j, h, isNine, isEleven;

    PolyA *a;
    PolyB *b;
    PolyC *c;

    e = &D_8005C9B0[model->index];
    high = (e->height * 4) / 5;
    low = (e->height * 77) / 100;
    part = e->parts;
    for (i = 0; i < e->count; i++, part++) {
        if (part->mesh != 0) {
            mesh = part->mesh;
            D_80056BD0 = part->px;
            D_80056BD4 = part->py;
            isNine = i == 9;
            isEleven = i == 0x11;
            D_80056BD8 = part->pz;
            a = mesh->polysA;
            for (j = 0; j < mesh->countA; j++, a++) {
                if (isNine) {
                    a->tag = 4;
                } else if (isEleven) {
                    a->tag = 5;
                } else {
                    h = part->pz + mesh->verts[(s16)a->idx >> 2].y;
                    if (h < -low) {
                        a->tag = 0;
                    } else if (high < h) {
                        a->tag = 3;
                    } else if (h < 0) {
                        a->tag = 1;
                    } else {
                        a->tag = 2;
                    }
                }
            }
            b = mesh->polysB;
            for (j = 0; j < mesh->countB; j++, b++) {
                if (isNine) {
                    b->tag = 4;
                } else if (isEleven) {
                    b->tag = 5;
                } else {
                    h = part->pz + mesh->verts[(s16)b->idx >> 2].y;
                    if (h < -low) {
                        b->tag = 0;
                    } else if (high < h) {
                        b->tag = 3;
                    } else if (h < 0) {
                        b->tag = 1;
                    } else {
                        b->tag = 2;
                    }
                }
            }
            c = mesh->polysC;
            for (j = 0; j < mesh->countC; j++, c++) {
                if (isNine) {
                    c->tag = 4;
                } else if (isEleven) {
                    c->tag = 5;
                } else {
                    h = part->pz + mesh->verts[(s16)c->idx >> 2].y;
                    if (h < -low) {
                        c->tag = 0;
                    } else if (high < h) {
                        c->tag = 3;
                    } else if (h < 0) {
                        c->tag = 1;
                    } else {
                        c->tag = 2;
                    }
                }
            }
            mesh->f2C = 0x238C;
            mesh->f38 = 0x238C;
            mesh->f3C = 0x64C000;
            mesh->f40 = 0x64C000;
        }
    }
}
