#include "common.h"
/** Trk_ReadPrimAnims @ 0x8002B8C4 (SLUS_009.24) [confirmed]
 * Read: for each slot animation (short count at slot+0x38 of 0x8005C9B8, stride 100) allocates elements of 0x24
 * with a pointer to a primitive field chosen by type 0-5 (mesh lists +0x1C..+0x30, strides
 * 0x18/0x1C/0x24/0x2C/0x3C/0x48), plus 8 alternative values. Only caller: Trk_Parse.
 */

typedef struct {
    s16 node;
    s16 prim;
    s16 kind;
    s16 index;
    s32 sub;
} PrimAnimHeader;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} Elem18;
typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Elem1C;
typedef struct {
    u8 pad0[0x18];
    s32 unk18[1];
    u8 pad1C[8];
} Elem24;
typedef struct {
    u8 pad0[0x1C];
    s32 unk1C[1];
    u8 pad20[0xC];
} Elem2C;
typedef struct {
    u8 pad0[0x18];
    s32 unk18[1];
    u8 pad1C[0x20];
} Elem3C;
typedef struct {
    u8 pad0[0x1C];
    s32 unk1C[1];
    u8 pad20[0x28];
} Elem48;

typedef struct {
    u8 pad0[0x1C];
    Elem18 *arr1C;
    Elem1C *arr20;
    Elem24 *arr24;
    Elem2C *arr28;
    Elem3C *arr2C;
    Elem48 *arr30;
} Model;

typedef struct {
    u8 pad0[8];
    Model **model;
} Prim;

typedef struct {
    u8 pad0[4];
    Prim *prims;
} PrimList;

typedef struct {
    u8 pad0[0x2C];
    PrimList *primList;
    u8 pad30[0xC];
} Node;

typedef struct {
    void *target;
    s32 data[8];
} PrimAnim;

typedef struct {
    s32 count;
    PrimAnim *anims;
} PrimAnimSet;

typedef struct {
    Node *nodes;
    u8 pad4[0x28];
    s16 primAnimSetCount;
    u8 pad2E[0xA];
    PrimAnimSet *primAnimSets;
    u8 pad3C[0x28];
} TrackSlot;

typedef struct {
    s32 data[8];
} Block32;

extern TrackSlot D_8005C9C4[];

void *memcpy(void *, const void *, u32);
void *Mem_Alloc(s32 size);

void Trk_ReadPrimAnims(s32 **stream, s32 slot)
{
    PrimAnimHeader hdr;
    PrimAnimSet *set;
    PrimAnim *anim;
    Prim *prim;
    Node *node;
    s32 *p;
    s32 i;
    s32 j;
    s32 n;

    p = *stream;
    set = Mem_Alloc(D_8005C9C4[slot].primAnimSetCount * 8);
    D_8005C9C4[slot].primAnimSets = set;
    for (i = 0; i < D_8005C9C4[slot].primAnimSetCount; i++, set++) {
        n = *p;
        set->count = n;
        anim = Mem_Alloc(n * sizeof(PrimAnim));
        p++;
        set->anims = anim;
        for (j = 0; j < set->count; j++, anim++) {
            {
                u8 *q = (u8 *)p;
                memcpy(&hdr.node, q, 2);
                memcpy(&hdr.prim, q + 2, 2);
                memcpy(&hdr.kind, q + 4, 2);
                memcpy(&hdr.index, q + 6, 2);
                memcpy(&hdr.sub, q + 8, 4);
            }
            p += 3;
            *(Block32 *)anim->data = *(Block32 *)p;
            p += 8;
            node = &D_8005C9C4[slot].nodes[hdr.node];
            prim = &node->primList->prims[hdr.prim];
            switch (hdr.kind) {
            case 0:
                anim->target = &(*prim->model)->arr1C[hdr.index].unk14;
                break;
            case 1:
                anim->target = &(*prim->model)->arr20[hdr.index].unk18;
                break;
            case 2:
                anim->target = &(*prim->model)->arr24[hdr.index].unk18[hdr.sub];
                break;
            case 3:
                anim->target = &(*prim->model)->arr28[hdr.index].unk1C[hdr.sub];
                break;
            case 4:
                anim->target = &(*prim->model)->arr2C[hdr.index].unk18[hdr.sub];
                break;
            case 5:
                anim->target = &(*prim->model)->arr30[hdr.index].unk1C[hdr.sub];
                break;
            }
        }
    }
    *stream = p;
}
