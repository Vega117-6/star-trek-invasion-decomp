#include "common.h"
/** Player_UpdateDeathSequence @ 0x80076564 (GAME.OVL) [confirmed]
 * Callback obj+0x48 installed on destruction: damps player velocities, rotates the camera around the wreck
 * (Math_RotateMatrixY, obj+0x54 += 10) for obj+0xB8 (counter) frames, with
 * Fx_SpawnExplosionAt/Fx_SpawnDebrisPieces/Snd_PlayExplosion on random model vertices and flashing of draw
 * obj+0x40, then Mission_Fail(6) if 1 player.
 */

typedef struct DeathEntry {
    u8 pad0[8];
    s32 f8;
    u8 padC[0xC4];
    s16 fD0;
    u8 padD2[2];
    u16 fD4;
    u8 padD6[0x22];
    s16 fF8;
    u8 padFA[2];
    s16 fFC;
    u8 padFE[0xE];
    s16 f10C;
    u8 pad10E[2];
    u16 f110;
    u8 pad112[0xAE];
} DeathEntry;

typedef struct ShipData {
    u8 pad0[0x2C];
    s32 f2C;
} ShipData;

typedef struct Player {
    ShipData *data;
    u8 pad4[9];
    s8 shift;
    u8 padE[6];
    s32 pos[3];
    u8 pad20[0x20];
    void (*draw)(void);
    u8 pad44[4];
    void (*update)(void);
    u8 pad4C[8];
    s32 angle;
    s32 index;
    u8 pad5C[0x50];
    s32 vec[3];
    s32 timer;
    u8 padBC[0x40];
    u32 flags;
    u8 pad100[0xC];
    s32 matrix[8];
    u8 pad12C[0x34];
    s16 model;
} Player;

typedef struct PosEntry {
    s32 x, y, z;
    u8 pad[164];
} PosEntry;

typedef struct Cell {
    s16 active;
    u8 pad2[0x56];
    s16 f58;
    u8 pad5A[2];
} Cell;

typedef struct Vert {
    s16 x, y, z, pad;
} Vert;

typedef struct Mesh {
    Vert *verts;
    u8 pad4[4];
    s16 count;
} Mesh;

typedef struct Holder {
    u8 pad0[8];
    Mesh **mesh;
} Holder;

typedef struct Pieces {
    u8 pad0[4];
    Holder *h;
} Pieces;

typedef struct ModelRef {
    u8 pad0[8];
    s32 ox, oy, oz;
    u8 pad14[0x18];
    Pieces *pieces;
} ModelRef;

typedef struct Model {
    ModelRef *ref;
} Model;

extern DeathEntry D_8005BDA8[];
extern PosEntry D_8005B540[];
extern Cell D_8005B470[];
typedef struct ModelSlot {
    ModelRef *ref;
    u8 pad[96];
} ModelSlot;

extern ModelSlot D_8005C9C4[];
extern s32 D_8005695C;
extern s16 D_80058DCA;
extern s16 D_80058E14;
extern s16 D_80058E16;
extern s32 D_8005BD10;

#define RAND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))

s32 Math_ApproachZero(s32, s32);
void Math_RotateMatrixY(s32 *, s32 *, s32);
void ApplyMatrixLV(s32 *, s32 *, s32 *);
s32 Math_RandRange(s32, s32);
void Fx_SpawnExplosionAt(s32, s32 *, s32);
void Fx_SpawnDebrisPieces(Player *, s32, s32 *, s32);
void Snd_PlayExplosion(s32 *, s32);
void Mission_Fail(s32);
void Cam_SaveState(s32);
void Callback_Nop(void);
void Player_DrawShip(void);
void Player_DrawDestroyedMessage(void);

void Player_UpdateDeathSequence(Player *obj) {
    DeathEntry *e;
    s32 m[8];
    s32 vec[3];
    s32 v[3];
    s32 pos[3];
    s16 flag;
    ModelRef *ref;
    s32 idx;
    s16 i;
    Mesh **pm;
    s32 r;
    Cell *c;

    e = &D_8005BDA8[obj->index];
    e->fD0 = Math_ApproachZero(e->fD0, (s16)e->fD4 >> 2);
    e->fD0 = Math_ApproachZero(e->fD0, (s16)e->fD4 >> 2);
    e->fF8 = Math_ApproachZero(e->fF8, -e->fFC >> 2);
    e->f10C = Math_ApproachZero(e->f10C, (s16)e->f110 >> 2);
    obj->data->f2C = Math_ApproachZero(obj->data->f2C, e->f8 >> 3);
    if (obj->timer > 0) {
        Math_RotateMatrixY(obj->matrix, m, obj->angle);
        ApplyMatrixLV(m, obj->vec, vec);
        obj->angle += 10;
        D_8005B540[obj->index].x = obj->pos[0] + vec[0];
        D_8005B540[obj->index].y = obj->pos[1] + vec[1];
        D_8005B540[obj->index].z = obj->pos[2] + vec[2];
        if (obj->timer < 30) {
            obj->draw = Callback_Nop;
            obj->flags &= 0xFFFEFFFF;
            flag = 0;
        } else {
            if (obj->timer < 60) {
                if (obj->timer & 1) {
                    obj->draw = Callback_Nop;
                } else {
                    obj->draw = Player_DrawShip;
                }
            }
            flag = 1;
        }
        if (Math_RandRange(0, 100) < 30 && flag) {
            ref = D_8005C9C4[obj->model].ref;
            pm = ref->pieces->h->mesh;
            r = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            i = (r & 0x7FFFFFFF) % (*pm)->count;
            v[0] = (*pm)->verts[i].x;
            v[1] = (*pm)->verts[i].y;
            v[2] = (*pm)->verts[i].z;
            v[0] += ref->ox;
            v[1] += ref->oy;
            v[2] += ref->oz;
            D_8005695C = r;
            if (obj->shift > 0) {
                v[0] = v[0] << obj->shift;
                v[1] = v[1] << obj->shift;
                v[2] = v[2] << obj->shift;
            } else {
                v[0] = v[0] >> -obj->shift;
                v[1] = v[1] >> -obj->shift;
                v[2] = v[2] >> -obj->shift;
            }
            ApplyMatrixLV(obj->matrix, v, pos);
            pos[0] += obj->pos[0];
            pos[1] += obj->pos[1];
            pos[2] += obj->pos[2];
            Fx_SpawnExplosionAt(0, pos, -4);
            if (RAND() & 1) {
                Fx_SpawnDebrisPieces(obj, RAND() & 3, pos, obj->shift);
            }
            if ((RAND() & 3) == 0) {
                Snd_PlayExplosion(pos, -2);
            }
        }
    }
    if (obj->timer > 0) {
        obj->timer--;
        if (obj->timer > 0) {
            return;
        }
    }
    if (D_80058DCA == 1) {
        Mission_Fail(6);
    } else if (D_80058E14 && D_80058E16) {
        D_8005BD10 = 6;
    } else {
        Cam_SaveState(obj->index);
        c = &D_8005B470[obj->index];
        c->active = 1;
        c->f58 = 4;
        obj->update = Callback_Nop;
        obj->draw = Player_DrawDestroyedMessage;
        obj->flags |= 0x800010;
    }
}
