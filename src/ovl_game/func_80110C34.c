/** Ship_UpdateComponentDestruction @ 0x80110C34 (GAME.OVL) [confirmed]
 * Counts +0x60: flashing of bit 1 of the part (every 3 frames <20, every 2 frames 20..39, then 2 out of 3), on
 * every even frame an explosion at a random vertex of the shape with size from max extent (thresholds
 * 8000/0x3a99/0x7531) and sound once in 4; at 0 calls Ship_OnPartDestroyed.
 */
#include "common.h"

typedef struct Vtx {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Vtx;

typedef struct MeshData {
    Vtx *verts;
    u8 pad4[4];
    s16 count;
} MeshData;

typedef struct MeshSub {
    MeshData *data;
} MeshSub;

typedef struct Mesh {
    u8 pad0[8];
    MeshSub *sub;
} Mesh;

typedef struct ModelInfo {
    u8 pad0[4];
    Mesh *mesh;
} ModelInfo;

typedef struct PartModel {
    s16 h0;
    s16 h2;
    s16 h4;
    u8 pad6[2];
    s32 ox;
    s32 oy;
    s32 oz;
    u8 pad14[0x2C - 0x14];
    ModelInfo *info;
} PartModel;

typedef struct PartObj {
    u8 pad0[0xC];
    s8 active;
    s8 shift;
    u8 padE[6];
    s32 x;
    s32 y;
    s32 z;
    u8 pad20[0x10C - 0x20];
    u8 matrix[0x30];
} PartObj;

typedef struct ParentMat {
    u8 pad0[0x10];
    u8 matrix[0x20];
    s32 tx;
    s32 ty;
    s32 tz;
} ParentMat;

typedef struct Holder {
    s32 flags;
    ParentMat *parent;
} Holder;

typedef struct Links {
    PartObj *obj;
    PartModel *model;
    Holder *holder;
    s32 timer;
} Links;

typedef struct Ship {
    u8 pad0[0x4C];
    void (*onDestroy)(struct Ship *ship);
    u8 pad50[4];
    Links links;
} Ship;

extern s32 D_8005695C;
extern void Ship_OnPartDestroyed(PartObj *obj, Holder *holder, PartModel *model);
extern void ApplyMatrixLV(void *m, s32 *in, s32 *out);
extern void Fx_SpawnExplosionAt(s32 a, s32 *pos, s32 size);
extern void Snd_PlayExplosion(s32 *pos, s32 size);

void Ship_UpdateComponentDestruction(Ship *ship) {
    Links *l = &ship->links;
    s32 vec[3];
    s32 pos[3];
    s32 t;
    s32 idx;
    s32 rng;
    s32 seed;
    s32 size;
    s32 kind;
    s32 vx;
    s32 vy;
    s32 vz;
    s32 m;
    s32 m2;
    s32 shift;

    ship->links.timer = ship->links.timer - 1;
    t = ship->links.timer;
    if (t > 0) {
        if (ship->links.obj->active == 0) {
            goto callback;
        }
        if (t < 0x14) {
            if (t % 3 == 0) {
                ship->links.holder->flags |= 1;
            } else {
                ship->links.holder->flags &= ~1;
            }
        } else if (t < 0x28) {
            if ((t & 1) == 0) {
                ship->links.holder->flags |= 1;
            } else {
                ship->links.holder->flags &= ~1;
            }
        } else {
            if (t % 3 == 0) {
                ship->links.holder->flags &= ~1;
            } else {
                ship->links.holder->flags |= 1;
            }
        }
        if (l->timer & 1) {
            return;
        }
        seed = D_8005695C;
        rng = ((-seed) >> 3) ^ (seed << 5);
        {
            MeshSub *sub = l->model->info->mesh->sub;

            idx = (rng & 0x7FFFFFFF) % sub->data->count;
            vx = sub->data->verts[idx].x;
            vec[0] = vx;
            vy = sub->data->verts[idx].y;
            vec[1] = vy;
            vz = sub->data->verts[idx].z;
            vec[2] = vz;
        }
        D_8005695C = rng;
        if (l->holder->parent != 0) {
            ApplyMatrixLV(l->holder->parent->matrix - 0 + 0, vec, vec);
            vec[0] = vec[0] + l->holder->parent->tx;
            vec[1] = vec[1] + l->holder->parent->ty;
            vec[2] = vec[2] + l->holder->parent->tz;
        } else {
            vec[0] = vx + l->model->ox;
            vec[1] = vy + l->model->oy;
            vec[2] = vz + l->model->oz;
        }
        if (l->obj->shift > 0) {
            vec[0] = vec[0] << l->obj->shift;
            vec[1] = vec[1] << l->obj->shift;
            vec[2] = vec[2] << l->obj->shift;
        } else {
            vec[0] = vec[0] >> -l->obj->shift;
            vec[1] = vec[1] >> -l->obj->shift;
            vec[2] = vec[2] >> -l->obj->shift;
        }
        ApplyMatrixLV(l->obj->matrix, vec, pos);
        pos[0] = pos[0] + l->obj->x;
        pos[1] = pos[1] + l->obj->y;
        pos[2] = pos[2] + l->obj->z;
        m = l->model->h0;
        m2 = l->model->h2;
        if (m < m2) {
            m = m2;
        }
        if (m < l->model->h4) {
            m = l->model->h4;
        }
        if (l->obj->shift > 0) {
            size = m << l->obj->shift;
        } else {
            size = m >> -l->obj->shift;
        }
        if (size >= 0x7531) {
            kind = 1;
            goto spawn;
        }
        if (size >= 0x3A99) {
            kind = 0;
            goto spawn;
        }
        kind = -2;
        if (size >= 0x1F41) {
            kind = -1;
            ship = 0;
        }
spawn:        Fx_SpawnExplosionAt(0, pos, kind);
        D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
        if ((D_8005695C & 3) == 0) {
            Snd_PlayExplosion(pos, kind);
        }
        return;
    }
    if (ship->links.obj->active != 0) {
        Ship_OnPartDestroyed(ship->links.obj, ship->links.holder, ship->links.model);
    }
callback:
    ship->onDestroy(ship);
}
