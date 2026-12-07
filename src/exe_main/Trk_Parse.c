/** Trk_Parse @ 0x8002BC50 (SLUS_009.24) [confirmed]
 * Checks the 'TREK' magic ('BAD .TRK -- %s') and scans the chunks MODL/TIMS/COLL/LODC/TEXS/ENGI/ARAY up to FINI.
 * Model slot at 0x8005C9B0, 100 bytes each.
 */
#include "common.h"

typedef struct { s16 x, y, z, w; } SVec;
typedef struct { s32 a, b; } Pair;
typedef struct { s32 a, b, c, d; } Quad4;
typedef struct { s16 d[0x244]; } ArayBlock;

typedef struct { s32 tag; s32 size; } Chunk;
typedef struct { s32 v; } Box;

typedef struct { u8 pad0[0xE]; s16 sE; } Mesh;
typedef struct { Mesh *mesh; s32 pad; } MeshSlot;
typedef struct { u8 pad0[8]; MeshSlot *ref; } LodItem;
typedef struct { s32 count; LodItem *items; } Lod;

typedef struct { s16 id; s16 count; void *data; } MdlKey;
typedef struct {
    s16 m[3][3];
    u8 pad12[0xE];
    Pair v20;
    s32 count;
    MdlKey *keys;
} Mdl;

typedef struct {
    Pair v00;
    Quad4 v08;
    Pair v18;
    Mdl *mdl;
    s32 f24;
    s32 lodCount;
    Lod *lods;
    s32 f30;
    s32 flags;
    s32 pad38;
} Node;

typedef struct {
    Pair v00;
    Quad4 v08;
    Pair v18;
    s16 s20;
    s16 s22;
    s16 s24;
    s16 pad26;
    Lod *lod;
    s32 f2C;
} Obj30;

typedef struct {
    s32 n;
    void *a;
    void *b;
    void *c;
    void *d;
    Pair v14;
} AnimSet;

typedef struct {
    s32 n0;
    void *p4;
    s32 n8;
    AnimSet *sets;
} Anim;

typedef struct {
    s32 flags;
    s32 f04;
    ArayBlock *aray;
    void *arr0C;
    s16 nodeCount;
    s16 objCount;
    Node *nodes;
    Obj30 *objs;
    s32 f1C;
    Box *f20;
    SVec dim;
    s16 inv[3];
    s16 f32;
    s16 n34;
    s16 n36;
    void *arr38;
    void *arr3C;
    s16 primAnimSetCount;
    s16 n42;
    s16 n44;
    s16 f46;
    s16 f48;
    s16 f4A;
    s32 f4C;
    void *arr50;
    s16 n54;
    s16 id;
    s16 f58;
    s16 f5A;
    void *arr5C;
    Anim *anim;
} Track;

typedef struct { u16 x; u16 y; s16 id; s16 pad; } TpEntry;
typedef struct { u16 f0; u16 f2; u16 f4; s16 id; } ClEntry;
typedef struct {
    s16 s0;
    s16 loaded;
    s16 n4;
    s16 n6;
    s16 a8[130];
    s16 a10C[130];
    TpEntry tp[130];
    ClEntry cl[130];
} TexCache;

typedef struct { u8 pad0[6]; u16 f6; u16 f8; u16 fA; u8 padC[0x14]; } TimInfo;
typedef struct { TimInfo *info; u16 cx; u16 cy; } TimDesc;

TexCache *D_800569E0;
s32 D_800569E8;
s32 D_800569EC;
s32 D_800569F0;
s32 D_80056B20;
TimInfo *D_80056B28;
typedef struct { u16 v; } U16Box;
U16Box D_80056B2C;
U16Box D_80056B2E;
typedef struct { s16 v; } S16Box;
S16Box D_80056B30;
S16Box D_80056B32;
S16Box D_80056B34;
extern s16 D_80058DD2;
extern char D_8005BBE8[];
extern char D_80017E64[];
extern MeshSlot D_8005C4D8[];
extern Track D_8005C9B0[];

void *Mem_Alloc(s32 size);
void *memcpy(void *, const void *, u32);
void memset_80042F00(void *, s32, s32);
s32 sprintf(char *, const char *, ...);
void Trk_ResetEngiList(void);
void Trk_LoadEngi(void *);
void Trk_LoadModl(void *, s32);
void Trk_LoadColl(void *, s32);
void Trk_ReadArray(s32 **stream, void *dst, s32 count, s32 size);
void Trk_ReadPrimAnims(s32 **stream, s32 slot);
MeshSlot *Trk_FindMeshById(s32 id);
void Trk_NegateMeshIds(void);
void Tim_Upload(void *, TimDesc *, s32, s32, s32, s32);
void Trk_RemapTexture(TimDesc *, Mesh *, s32);
void Trk_AttachEngineMeshes(Track *);

#define TRK D_8005C9B0[D_800569EC]

s32 Trk_Parse(u8 *data, s32 arg1, char *name)
{
    TimInfo info;
    s32 *stream;
    Chunk *hdr;
    s32 done;
    s32 base;
    s32 collIdx;
    u8 negate;
    u8 engCount;
    s32 texIdx;
    s32 i;
    s32 j;
    s32 k;
    s32 id;
    s32 idx;
    Node *n;
    Obj30 *o;
    Obj30 *p;
    Lod *lod;
    LodItem *it;
    Mdl *m;
    MeshSlot *slot;
    TexCache *c;
    s32 clutId;
    s32 tpId;
    u16 old;
    s32 trkId;

    base = D_800569E8;
    Trk_ResetEngiList();
    collIdx = 0;
    negate = 0;
    TRK.f58 = 1;
    TRK.f48 = D_800569E8;
    texIdx = 0;
    engCount = 0;
    if (*(s32 *)data == 0x4B455254) {
        stream = (s32 *)data;
        if (D_800569F0 != 0) {
            trkId = ((s32 *)data)[2];
            for (i = 0; i < D_800569EC; i++) {
                if (D_8005C9B0[i].id == trkId) {
                    return i;
                }
            }
        } else {
            trkId = 0;
        }
        TRK.id = trkId;
        data += 0xC;
    } else {
        sprintf(D_8005BBE8, D_80017E64, name);
    }
    done = 0;
    do {
        hdr = (Chunk *)data;
        data += 8;
        switch (hdr->tag) {
        case 0x49474E45:
            Trk_LoadEngi(data);
            break;
        case 0x43444F4C:
            stream = (s32 *)data;
            i = *stream++;
            stream = (s32 *)((u8 *)stream + i);
            TRK.nodeCount = ((s16 *)stream)[0];
            TRK.objCount = ((s16 *)stream)[1];
            stream++;
            if (TRK.nodeCount != 0) {
                TRK.nodes = Mem_Alloc(TRK.nodeCount * sizeof(Node));
            }
            if (TRK.objCount != 0) {
                TRK.objs = Mem_Alloc(TRK.objCount * sizeof(Obj30));
            }
            memset_80042F00(TRK.nodes, 0, TRK.nodeCount * sizeof(Node));
            memset_80042F00(TRK.objs, 0, TRK.objCount * sizeof(Obj30));
            TRK.n44 = *stream;
            stream++;
            Trk_ReadArray(&stream, &TRK.arr0C, TRK.n44, 4);
            *(SVec *)&TRK.dim = *(SVec *)stream;
            stream += 2;
            if (TRK.dim.x != 0 && TRK.dim.y != 0 && TRK.dim.z != 0) {
                TRK.inv[0] = 0x1000000 / TRK.dim.x;
                TRK.inv[1] = 0x1000000 / TRK.dim.y;
                TRK.inv[2] = 0x1000000 / TRK.dim.z;
            } else {
                TRK.inv[0] = 1;
                TRK.inv[1] = 1;
                TRK.inv[2] = 1;
            }
            TRK.n34 = *stream;
            stream++;
            Trk_ReadArray(&stream, &TRK.arr38, TRK.n34, 8);
            TRK.n36 = *stream;
            stream++;
            Trk_ReadArray(&stream, &TRK.arr3C, TRK.n36, 0x14);
            TRK.n54 = *stream;
            stream++;
            Trk_ReadArray(&stream, &TRK.arr5C, TRK.n54, 0x2C);
            TRK.flags = *stream;
            stream++;
            if (TRK.flags & 2 || TRK.flags & 4) {
                TRK.f20 = Mem_Alloc(4);
                TRK.f20->v = *stream;
                stream++;
                for (i = 0; i < TRK.objCount; i++) {
                    o = &TRK.objs[i];
                    o->f2C = 0;
                    o->s20 = *stream;
                    stream++;
                    o->s22 = *stream;
                    stream++;
                    o->s24 = *stream;
                    stream++;
                    o->v08 = *(Quad4 *)stream;
                    stream += 4;
                    o->v18 = *(Pair *)stream;
                    stream += 2;
                    o->v00 = *(Pair *)stream;
                    stream += 2;
                    o->lod = Mem_Alloc(8);
                    lod = o->lod;
                    lod->count = *stream;
                    stream++;
                    lod->items = Mem_Alloc(lod->count * sizeof(LodItem));
                }
            } else if (TRK.nodeCount != 0) {
                for (i = 0; i < TRK.nodeCount; i++) {
                    n = &TRK.nodes[i];
                    n->f30 = 0;
                    n->flags = *stream;
                    stream++;
                    if (n->flags & 4) {
                        engCount++;
                    }
                    n->v08 = *(Quad4 *)stream;
                    stream += 4;
                    n->v18 = *(Pair *)stream;
                    stream += 2;
                    if (*stream != 0) {
                        n->mdl = Mem_Alloc(sizeof(Mdl));
                        n->mdl->count = *stream;
                        stream++;
                        *(SVec *)&D_80056B30 = *(SVec *)stream;
                        n->mdl->m[0][0] = D_80056B30.v;
                        n->mdl->m[1][0] = D_80056B32.v;
                        stream += 2;
                        n->mdl->m[2][0] = D_80056B34.v;
                        *(SVec *)&D_80056B30 = *(SVec *)stream;
                        n->mdl->m[0][1] = D_80056B30.v;
                        stream += 2;
                        n->mdl->m[1][1] = D_80056B32.v;
                        n->mdl->m[2][1] = D_80056B34.v;
                        *(SVec *)&D_80056B30 = *(SVec *)stream;
                        stream += 2;
                        n->mdl->m[0][2] = D_80056B30.v;
                        n->mdl->m[1][2] = D_80056B32.v;
                        n->mdl->m[2][2] = D_80056B34.v;
                        n->mdl->v20 = *(Pair *)stream;
                        stream += 2;
                        n->mdl->keys = Mem_Alloc(n->mdl->count * sizeof(MdlKey));
                        for (j = 0; j < n->mdl->count; j++) {
                            *(s32 *)&n->mdl->keys[j] = *stream;
                            stream++;
                            Trk_ReadArray(&stream, &n->mdl->keys[j].data, n->mdl->keys[j].count, 0x10);
                        }
                    } else {
                        n->mdl = NULL;
                        stream++;
                    }
                    n->v00 = *(Pair *)stream;
                    stream += 2;
                    n->f24 = *stream;
                    stream++;
                    n->lodCount = *stream;
                    stream++;
                    lod = Mem_Alloc(n->lodCount * sizeof(Lod));
                    n->lods = lod;
                    for (j = 0; j < n->lodCount; j++, lod++) {
                        lod->count = *stream;
                        stream++;
                        lod->items = Mem_Alloc(lod->count * sizeof(LodItem));
                    }
                }
            }
            if (TRK.flags & 2 || TRK.flags & 4) {
                o = TRK.objs;
                for (i = 0; i < TRK.objCount; i++, o++) {
                    lod = o->lod;
                    it = lod->items;
                    idx = base + o->s20;
                    for (k = 0; k < lod->count; k++, it++) {
                        if (D_80056B20 == 0 || (it->ref = Trk_FindMeshById(o->s24)) == NULL) {
                            it->ref = &D_8005C4D8[idx];
                            do { idx++; } while (0);
                        }
                    }
                }
                negate = 1;
            } else {
                idx = base;
                for (i = 0; i < TRK.nodeCount; i++) {
                    n = &TRK.nodes[i];
                    for (j = 0, lod = n->lods; j < n->lodCount; j++, lod++) {
                        it = lod->items;
                        for (k = 0; k < lod->count; k++, it++) {
                            it->ref = &D_8005C4D8[idx];
                            idx++;
                        }
                    }
                }
            }
            TRK.primAnimSetCount = *stream;
            stream++;
            if (TRK.primAnimSetCount != 0) {
                Trk_ReadPrimAnims(&stream, D_800569EC);
            }
            TRK.n42 = *stream;
            stream++;
            Trk_ReadArray(&stream, &TRK.arr50, TRK.n42, 0xC);
            if (engCount != 0) {
                TRK.anim = Mem_Alloc(0x10);
                TRK.anim->n0 = *stream;
                stream++;
                TRK.anim->p4 = Mem_Alloc(TRK.anim->n0 * 8);
                memcpy(TRK.anim->p4, stream, TRK.anim->n0 * 8);
                stream += TRK.anim->n0 * 2;
                TRK.anim->n8 = *stream;
                stream++;
                TRK.anim->sets = Mem_Alloc(TRK.anim->n8 * sizeof(AnimSet));
                for (i = 0; i < TRK.anim->n8; i++) {
                    TRK.anim->sets[i].n = *stream;
                    stream++;
                    TRK.anim->sets[i].a = Mem_Alloc(TRK.anim->sets[i].n * 8);
                    memcpy(TRK.anim->sets[i].a, stream, TRK.anim->sets[i].n * 8);
                    stream += TRK.anim->sets[i].n * 2;
                    TRK.anim->sets[i].b = Mem_Alloc(TRK.anim->sets[i].n * 8);
                    memcpy(TRK.anim->sets[i].b, stream, TRK.anim->sets[i].n * 8);
                    stream += TRK.anim->sets[i].n * 2;
                    TRK.anim->sets[i].c = Mem_Alloc(TRK.anim->sets[i].n * 8);
                    memcpy(TRK.anim->sets[i].c, stream, TRK.anim->sets[i].n * 8);
                    stream += TRK.anim->sets[i].n * 2;
                    TRK.anim->sets[i].d = Mem_Alloc(TRK.anim->sets[i].n * 8);
                    memcpy(TRK.anim->sets[i].d, stream, TRK.anim->sets[i].n * 8);
                    stream += TRK.anim->sets[i].n * 2;
                    TRK.anim->sets[i].v14 = *(Pair *)stream;
                    stream += 2;
                }
            }
            break;
        case 0x4C444F4D:
            Trk_LoadModl(data, hdr->size);
            break;
        case 0x4C4C4F43:
            Trk_LoadColl(data, collIdx++);
            break;
        case 0x59415241:
            TRK.aray = Mem_Alloc(sizeof(ArayBlock));
            *TRK.aray = *(ArayBlock *)data;
            break;
        case 0x534D4954:
            if (D_800569E0->loaded == 0 || D_800569F0 == 0) {
                Tim_Upload(data, (TimDesc *)&D_80056B28, 1, 1, 1, 0);
            } else {
                clutId = D_800569E0->a8[texIdx];
                tpId = D_800569E0->a10C[texIdx];
                ((TimDesc *)&D_80056B28)->info = &info;
                for (i = 0; i < D_800569E0->n6; i++) {
                    if (D_800569E0->tp[i].id == tpId) {
                        D_80056B2C.v = D_800569E0->tp[i].x;
                        D_80056B2E.v = D_800569E0->tp[i].y;
                        goto clut;
                    }
                }
                Tim_Upload(data, (TimDesc *)&D_80056B28, 0, 1, 1, 0);
                D_800569E0->tp[D_800569E0->n6].id = tpId;
                D_800569E0->tp[D_800569E0->n6].x = D_80056B2C.v;
                D_800569E0->tp[D_800569E0->n6].y = D_80056B2E.v;
                old = D_800569E0->n6;
                D_800569E0->n6 = old + 1;
                if (D_800569E0->n6 >= 0x82) {
                    D_800569E0->n6 = old;
                }
            clut:
                for (i = 0; i < D_800569E0->n4; i++) {
                    if (D_800569E0->cl[i].id == clutId) {
                        ((TimDesc *)&D_80056B28)->info->f8 = D_800569E0->cl[i].f0;
                        ((TimDesc *)&D_80056B28)->info->fA = D_800569E0->cl[i].f2;
                        ((TimDesc *)&D_80056B28)->info->f6 = D_800569E0->cl[i].f4;
                        goto remap;
                    }
                }
                Tim_Upload(data, (TimDesc *)&D_80056B28, 1, 0, 1, 0);
                c = D_800569E0;
                c->cl[c->n4].id = clutId;
                c->cl[c->n4].f4 = ((TimDesc *)&D_80056B28)->info->f6;
                c->cl[c->n4].f0 = ((TimDesc *)&D_80056B28)->info->f8;
                c->cl[c->n4].f2 = ((TimDesc *)&D_80056B28)->info->fA;
                old = c->n4;
                c->n4 = old + 1;
                if (c->n4 >= 0x82) {
                    c->n4 = old;
                }
            }
        remap:
            for (i = 0; i < TRK.nodeCount; i++) {
                n = &TRK.nodes[i];
                for (j = 0, lod = n->lods; j < n->lodCount; j++, lod++) {
                    for (k = 0, it = lod->items; k < lod->count; k++, it++) {
                        if (it->ref->mesh->sE >= 0) {
                            Trk_RemapTexture((TimDesc *)&D_80056B28, it->ref->mesh, texIdx);
                        }
                    }
                }
            }
            for (i = 0; i < TRK.objCount; i++) {
                o = &TRK.objs[i];
                lod = o->lod;
                for (k = 0, it = lod->items; k < lod->count; k++, it++) {
                    if (it->ref->mesh->sE >= 0) {
                        Trk_RemapTexture((TimDesc *)&D_80056B28, it->ref->mesh, texIdx);
                    }
                }
            }
            texIdx++;
            break;
        case 0x53584554:
            if (D_800569F0 != 0 && D_80058DD2 == 0) {
                stream = (s32 *)data;
                texIdx = stream[0];
                stream += 2;
                id = ((s32 *)data)[1];
                if (D_800569E0->s0 == -1) {
                    D_800569E0->s0 = id;
                }
                for (i = 0; i < texIdx; i++) {
                    D_800569E0->a8[i] = stream[0];
                    D_800569E0->a10C[i] = stream[1];
                    stream += 2;
                }
                texIdx = 0;
                D_800569E0->loaded = 1;
            }
            break;
        case 0x50505050:
            break;
        case 0x494E4946:
            done = 1;
            break;
        }
        data += hdr->size;
    } while (done == 0);
    if (negate != 0) {
        Trk_NegateMeshIds();
        D_80056B20 = 1;
    }
    Trk_AttachEngineMeshes(&TRK);
    return D_800569EC++;
}
