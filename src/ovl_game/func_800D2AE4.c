/** BorgTube_InitSpinnerElement @ 0x800D2AE4 (GAME.OVL) [confirmed]
 * Only for 0x800 elements (bgtutu) from CreateElements: barycenter of a mesh triangle (plus offset *0x4b>>10) or
 * position from node+0x10..0x14, Model_NodeToWorld, Obj_FindNearestPartFace, Math_LookAtMatrix in element+4,
 * params 80117154; creates no beams.
 */
#include "common.h"

typedef struct Vtx { s16 x, y, z, w; } Vtx;
typedef struct Mesh {
    Vtx *verts;
    Vtx *normals;
    u8 pad8[0x8];
    s16 f10;
    s16 f12;
    u8 pad14[2];
    s16 f16;
    u8 pad18[4];
    s16 *tris;
    s16 *quadsA;
    s16 *trisB;
    s16 *quadsB;
} Mesh;
typedef struct Lvl3 { Mesh *mesh; } Lvl3;
typedef struct Lvl2 { u8 pad[8]; Lvl3 *next; } Lvl2;
typedef struct Lvl1 { u8 pad[4]; Lvl2 *next; } Lvl1;
typedef struct Def {
    u8 pad0[0x18];
    s16 rx, ry, rz;
    u8 pad1e[0x28 - 0x1E];
    Lvl1 *next;
} Def;
typedef struct Entry { Def *def; u8 pad[96]; } Entry;
typedef struct Model { u8 pad[0x10C]; s32 mat[8]; u8 pad12c[0x160 - 0x12C]; s16 idx; } Model;
typedef struct Owner { Model *model; } Owner;
typedef struct Cfg { u8 pad[0x10]; u16 x, y, z; } Cfg;
typedef struct Piece {
    u8 pad0[4];
    s32 mat[0x20 / 4];
    s32 pos[3];
    u8 pad30[0x58 - 0x30];
    s32 node;
    u8 pad5c[0x68 - 0x5C];
    void *f68;
} Piece;

extern Entry D_8005C9C8[];
extern s32 D_80117154;

void Model_NodeToWorld(void *model, s32 *pos, s32 node, s32 *out);
void Obj_FindNearestPartFace(Owner *o, s32 node, s32 *pos, s32 *out, s16 *face);
void Math_LookAtMatrix(s32 *from, s32 *to, s32 *out);
void Math_OrthonormalizeMatrix(s32 *m);
void Math_EulerToMatrix(s32 *out, s32 x, s32 y, s32 z);
void MulMatrix0(void *a, void *b, void *c);

void BorgTube_InitSpinnerElement(Owner *o, Piece *e, Cfg *c)
{
    s16 nrm[4];
    s32 world[4];
    s32 local[4];
    s32 up[4];
    s32 dir[4];
    s32 tmp[8];
    s32 rot[8];
    Def *d;
    Mesh *m;
    s16 *f;
    s32 ni;
    s32 ci;
    Vtx *vb;
    Vtx *vc;
    Vtx *nv;
    Vtx *va;
    Vtx *v;

    d = D_8005C9C8[o->model->idx].def;
    m = d->next->next->next->mesh;
    if (m->f12 != 0) {
        f = m->quadsA;
        v = m->verts;
        va = v + f[0];
        vb = v + f[1];
        vc = v + f[2];
        nv = m->normals + f[4];
    } else if (m->f16 != 0) {
        f = m->quadsB;
        v = m->verts;
        va = v + f[0];
        vb = v + f[1];
        vc = v + f[2];
        nv = m->normals + f[4];
    } else {
        if (m->f10 != 0) {
            f = m->tris;
        } else {
            f = m->trisB;
        }
        v = m->verts;
        va = v + f[0];
        vb = v + f[1];
        vc = v + f[2];
        nv = m->normals + f[3];
    }
    if ((c->x | c->y | c->z) == 0) {
        e->pos[0] = (va->x + vb->x + vc->x) / 3;
        e->pos[1] = (va->y + vb->y + vc->y) / 3;
        e->pos[2] = (va->z + vb->z + vc->z) / 3;
        e->pos[0] += nv->x * 75 >> 10;
        e->pos[1] += nv->y * 75 >> 10;
        e->pos[2] += nv->z * 75 >> 10;
    } else {
        e->pos[0] = (s16)c->x;
        e->pos[1] = (s16)c->y;
        e->pos[2] = (s16)c->z;
    }
    Model_NodeToWorld(o->model, e->pos, e->node, local);
    Obj_FindNearestPartFace(o, e->node, local, world, nrm);
    up[0] = 0;
    up[1] = 0;
    up[2] = 0x1000;
    dir[0] = -nrm[0];
    dir[1] = -nrm[1];
    dir[2] = -nrm[2];
    Math_LookAtMatrix(up, dir, e->mat);
    e->f68 = &D_80117154;
    Math_OrthonormalizeMatrix(e->mat);
    Math_EulerToMatrix(rot, d->rx, d->ry, d->rz);
    MulMatrix0(&o->model->mat, rot, tmp);
    MulMatrix0(tmp, e->mat, e->mat);
}
