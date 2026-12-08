#include "common.h"
/** Versus_UpdateDestroyedPlayer @ 0x800C95BC (GAME.OVL) [confirmed]
 * Callback of Versus_StartMatchEnd. Handles drawing and explosions during death. When Obj+0xB8 expires restores
 * the ship and checks both scores (0x8005BE50 and 0x8005C010) against 0x8005BD48. Positive threshold reached:
 * zeroes the round timer and calls Versus_EndRound(0). Otherwise goes to preparation state 2.
 */

typedef struct DeathEntry {
    u8 pad0[0xA8];
    s16 score;
    u8 padAA[0xCA - 0xAA];
    s16 fCA;
    u8 padCC[0x1C0 - 0xCC];
} DeathEntry;

typedef struct Player {
    void *data;
    u8 pad4[9];
    s8 shift;
    u8 padE[6];
    s32 pos[3];
    u8 pad20[0x20];
    void (*draw)(void);
    void (*draw2)(void);
    u8 pad48[0x70];
    s32 timer;
    u8 padBC[0x40];
    u32 flags;
    u8 pad100[0xC];
    s32 matrix[8];
    u8 pad12C[0x34];
    s16 model;
} Player;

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

typedef struct ModelSlot {
    ModelRef *ref;
    u8 pad[96];
} ModelSlot;

extern DeathEntry D_8005BDA8[];
extern ModelSlot D_8005C9C4[];
extern s32 g_RandomSeed;
extern Player *g_PlayerShips;
extern s32 D_8005BD48[];
extern s16 D_8011DAE6;
extern s16 D_8011DAF0[];
extern s16 D_8011DAF2[];

void ApplyMatrixLV(s32 *, s32 *, s32 *);
s32 Math_RandRange(s32, s32);
void Fx_SpawnExplosionAt(s32, s32 *, s32);
void Snd_PlayExplosion(s32 *, s32);
void Callback_Nop(void);
void Player_DrawShip(void);
void Versus_ResetPlayerShip(Player *, s32);
void Versus_PlacePlayerShip(Player *, s32);
void Versus_EndRound(s32);
void Cloak_Start(Player *, DeathEntry *, s32, s32);

void Versus_UpdateDestroyedPlayer(Player *obj) {
    s32 v[3];
    s32 pos[3];
    s32 flag;
    s32 side;
    ModelRef *ref;
    Mesh **pm;
    s32 r;
    s32 i;

    side = obj != g_PlayerShips;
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
        r = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        i = (r & 0x7FFFFFFF) % (*pm)->count;
        v[0] = (*pm)->verts[i].x;
        v[1] = (*pm)->verts[i].y;
        v[2] = (*pm)->verts[i].z;
        v[0] += ref->ox;
        v[1] += ref->oy;
        v[2] += ref->oz;
        g_RandomSeed = r;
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
        if (((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & 3) == 0) {
            Snd_PlayExplosion(pos, -2);
        }
    }
    if (--obj->timer <= 0) {
        Versus_ResetPlayerShip(obj, side);
        Versus_PlacePlayerShip(obj, side);
        obj->draw = Player_DrawShip;
        if (D_8005BD48[0] != 0 && (D_8005BDA8[0].score >= D_8005BD48[0] || D_8005BDA8[1].score >= D_8005BD48[0])) {
            D_8011DAE6 = 0;
            Versus_EndRound(0);
            D_8005BDA8[side].fCA = 1;
        } else {
            D_8011DAF0[0] = 2;
            D_8011DAF2[0] = 60;
            obj->draw2 = obj->draw;
            Cloak_Start(obj, &D_8005BDA8[side], 1, 1);
            D_8005BDA8[side].fCA = 0;
        }
    }
}
