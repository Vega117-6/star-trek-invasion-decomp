#include "common.h"
/** Trk_AttachEngineMeshes @ 0x80038458 (SLUS_009.24) [confirmed]
 * For each part (+0x34 bit 8, stride 0x3C) takes an ENGI record into part+0x38, assigns transformed vertex
 * buffers (scratchpad 0x1F800000 or Mem_Alloc), converts indices to offsets (x4, x0xC) and frees surplus records
 * ('Freeing surplus engine...'). Called from Trk_Parse.
 */

typedef struct { u8 pad0[4]; s16 key; u16 u6; u8 pad8[0x10]; } Vtx;
typedef struct { u8 pad0[4]; s16 k0; s16 i0; u8 *o0; s16 k1; s16 i1; u8 *o1; s16 k2; s16 i2; u8 *o2; } Tri;
typedef struct { u8 pad0[4]; s16 k0; s16 i0; u8 *o0; s16 k1; s16 i1; u8 *o1; s16 k2; s16 i2; u8 *o2; s16 k3; s16 i3; u8 *o3; } Quad;
typedef struct {
    s16 nA; s16 nVtx; s16 nTri; s16 nQuad;
    s32 f8; Vtx *vtx; Tri *tri; Quad *quad;
    s32 *f18; s32 *f1C; u8 *f20; s32 *f24; s32 *f28;
} EngMesh;
typedef struct { u8 pad0[8]; s32 **p; } ModelB;
typedef struct { u8 pad0[4]; ModelB *b; } ModelA;
typedef struct { u8 pad0[0x2C]; ModelA *model; u32 pad30; u32 flags; EngMesh *mesh; } Entry;
typedef struct { u32 flags; u8 pad4[0xC]; s16 count; u8 pad12[2]; u8 *entries; u8 pad18[0x2E]; u16 attached; } Track;

extern s32 Mem_Alloc(s32 size);
extern void Mem_Free(void *p);
extern EngMesh *Trk_NextEngineMesh();
extern void printf(char *fmt);
extern char D_80018960[];
extern s32 D_80059AD8[];
extern s32 D_8005AB70[];
extern s32 D_8005AF90[];
extern s32 D_80066A28[];
s32 D_80056A84;
s32 D_80056A88;
s32 D_80056A8C;

#define RELOC(i, k, o) \
    if (m->vtx[m->tri->i].key == m->tri->k) o = buf + m->tri->i * 12; else o = buf + m->tri->i * 12 + 1;

void Trk_AttachEngineMeshes(Track *trk) {
    s32 unused[2];
    s32 i;
    s32 j;
    Entry *e;
    EngMesh *m;
    s32 *src;
    s32 left;
    u8 *pool;
    s32 sz;
    Tri *t;
    Quad *q;
    Vtx *v;

    i = 0;
    e = (Entry *)trk->entries;
    trk->attached = 0;
    if (trk->count > 0) {
        do {
            src = *e->model->b->p;
            if (e->flags & 8) {
                trk->attached++;
                trk->flags |= 0x800;
                m = Trk_NextEngineMesh();
                e->mesh = m;
                left = 0x400;
                pool = (u8 *)0x1F800000;
                sz = m->nVtx * 12;
                m->f8 = *src;
                if (sz <= left) {
                    m->f20 = pool;
                    left -= sz;
                    pool += sz;
                } else {
                    m->f20 = (u8 *)Mem_Alloc(sz);
                }
                sz = m->nA * 4;
                if (left >= sz) {
                    m->f18 = (s32 *)pool;
                    left -= sz;
                    pool += sz;
                } else {
                    m->f18 = D_80059AD8;
                }
                sz = m->nA * 4;
                if (left >= sz) {
                    m->f1C = (s32 *)pool;
                    left -= sz;
                    pool += sz;
                } else {
                    m->f1C = D_8005AB70;
                }
                sz = m->nA * 4;
                if (left >= sz) {
                    m->f24 = (s32 *)pool;
                    left -= sz;
                    pool += sz;
                } else {
                    m->f24 = D_8005AF90;
                }
                if (left >= 0x18) {
                    m->f28 = (s32 *)pool;
                } else {
                    m->f28 = D_80066A28;
                }
                for (j = 0, t = m->tri; j < m->nTri; j++, t++) {
                    s32 ix;
                    ix = t->i0;
                    if (m->vtx[ix].key == t->k0) t->o0 = m->f20 + ix * 12; else t->o0 = m->f20 + ix * 12 + 1;
                    ix = t->i1;
                    if (m->vtx[ix].key == t->k1) t->o1 = m->f20 + ix * 12; else t->o1 = m->f20 + ix * 12 + 1;
                    ix = t->i2;
                    if (m->vtx[ix].key == t->k2) t->o2 = m->f20 + ix * 12; else t->o2 = m->f20 + ix * 12 + 1;
                }
                for (j = 0, q = m->quad; j < m->nQuad; j++, q++) {
                    s32 ix;
                    ix = q->i0;
                    if (m->vtx[ix].key == q->k0) q->o0 = m->f20 + ix * 12; else q->o0 = m->f20 + ix * 12 + 1;
                    ix = q->i1;
                    if (m->vtx[ix].key == q->k1) q->o1 = m->f20 + ix * 12; else q->o1 = m->f20 + ix * 12 + 1;
                    ix = q->i2;
                    if (m->vtx[ix].key == q->k2) q->o2 = m->f20 + ix * 12; else q->o2 = m->f20 + ix * 12 + 1;
                    ix = q->i3;
                    if (m->vtx[ix].key == q->k3) q->o3 = m->f20 + ix * 12; else q->o3 = m->f20 + ix * 12 + 1;
                }
                for (j = 0, t = m->tri; j < m->nTri; j++, t++) {
                    *(u16 *)&t->k0 *= 4;
                    *(u16 *)&t->k1 *= 4;
                    *(u16 *)&t->k2 *= 4;
                    t->i0 *= 12;
                    t->i1 *= 12;
                    t->i2 *= 12;
                }
                for (j = 0, q = m->quad; j < m->nQuad; j++, q++) {
                    *(u16 *)&q->k0 *= 4;
                    *(u16 *)&q->k1 *= 4;
                    *(u16 *)&q->k2 *= 4;
                    *(u16 *)&q->k3 *= 4;
                    q->i0 *= 12;
                    q->i1 *= 12;
                    q->i2 *= 12;
                    q->i3 *= 12;
                }
                for (j = 0, v = m->vtx; j < m->nVtx; j++, v++) {
                    *(u16 *)&v->key *= 4;
                    v->u6 *= 4;
                }
            } else {
                e->mesh = 0;
                e->flags &= ~8;
            }
            i++;
            e = (Entry *)((u8 *)e + 0x3C);
        } while (i < trk->count);
    }
    while (D_80056A88 < D_80056A84) {
        printf(D_80018960);
        m = Trk_NextEngineMesh();
        Mem_Free(m->tri);
        Mem_Free(m->quad);
        Mem_Free(m->vtx);
        Mem_Free(m);
    }
    D_80056A8C = 0;
}
