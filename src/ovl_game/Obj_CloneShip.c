#include "common.h"
/** Obj_CloneShip @ 0x8010D528 (GAME.OVL) [confirmed]
 * Ship_Create(type obj+0x160, pos +0x14..0x1C, 1) and copies velocity +0x20..0x34, matrix +0x10C..0x12C, flags
 * +0xFC/+0x100/+0x104 (clearing bits), 6+6 shorts of ext+8/+0x18, ext+0x50/+0x26 and obj+0xD; no direct caller.
 */

typedef struct Quad { s32 a, b, c, d; } Quad;

typedef struct ShipModel {
    u8 pad0[8];
    u16 a[6];
    u8 padC[0x18 - 0x14];
    u16 b[6];
    u8 pad24[2];
    u8 f26;
    u8 pad27[0x50 - 0x27];
    s32 f50;
    u8 pad54[0x6E - 0x54];
    u16 f6E;
    u8 pad70[0xC8 - 0x70];
    u16 fC8;
} ShipModel;

typedef struct Ship {
    ShipModel *model;
    u8 pad4[9];
    u8 fD;
    u8 padE[6];
    s32 x, y, z;
    s32 f20, f24, f28, f2C, f30, f34;
    u8 pad38[0xFC - 0x38];
    u32 flags0;
    u32 flags1;
    u32 flags2;
    u8 pad108[4];
    Quad g0;
    Quad g1;
    u8 pad12C[0x140 - 0x12C];
    s32 f140;
    u8 pad144[0x160 - 0x144];
    s16 type;
    u8 pad162[5];
    u8 f167;
} Ship;

extern Ship *Ship_Create(s16 type, s32 x, s32 y, s32 z, s32 flag);

Ship *Obj_CloneShip(Ship *src) {
    Ship *dst;
    s32 i;
    u32 f0, f1, f2;

    dst = Ship_Create(src->type, src->x, src->y, src->z, 1);
    dst->f20 = src->f20;
    dst->f24 = src->f24;
    dst->f28 = src->f28;
    dst->f2C = src->f2C;
    dst->f30 = src->f30;
    dst->f34 = src->f34;
    dst->g0 = src->g0;
    dst->g1 = src->g1;
    dst->model->fC8 = src->model->fC8;
    dst->model->f6E = src->model->f6E;
    dst->flags0 = src->flags0;
    dst->flags1 = src->flags1;
    dst->flags2 = src->flags2;
    dst->f140 = src->f140;
    dst->f167 = src->f167;
    for (i = 0; i < 6; i++) {
        dst->model->a[i] = src->model->a[i];
        dst->model->b[i] = src->model->b[i];
    }
    dst->model->f50 = src->model->f50;
    dst->model->f26 = src->model->f26;
    dst->flags0 &= ~0x200000;
    dst->flags0 &= ~0x8000000;
    dst->flags1 &= ~0x100;
    dst->flags1 &= ~0x200;
    dst->flags1 &= ~0x4000000;
    dst->flags2 &= ~0x40000000;
    dst->flags2 &= ~0x1000000;
    dst->flags2 &= ~0x2000000;
    dst->fD = src->fD;
    return dst;
}
