#include "common.h"
/** Boss_FireEnergyNet @ 0x80101560 (GAME.OVL) [confirmed]
 * If 8011FCCC==0 turns it on, creates Ship_Create(0,position of hardpoint type 0x15) with the boss orientation,
 * model = the player's model, scale from the type table +0x10 (x3 if the player is immune/far <25001), flash,
 * net data 8011FCD0 (+4=1000, +9 mode), matrix in 8011FC9C+0x988.
 */

typedef struct Q4 {
    s32 a, b, c, d;
} Q4;

typedef struct ShipData {
    u8 pad00[0x28];
    s32 hullA;
    s32 hullB;
    s32 hullC;
    u8 pad34[0xC8 - 0x34];
    s16 typeIndex;
} ShipData;

typedef struct Ship {
    ShipData *data;
    u8 pad04[0x104 - 4];
    u32 flags;
    u8 pad108[0x10C - 0x108];
    Q4 mat0;
    Q4 mat1;
} Ship;

typedef struct NetState {
    Ship *ship;
    s32 timer;
    u8 pad08;
    u8 kind;
    s16 phase;
    s32 energy;
} NetState;

typedef struct ShipType {
    u8 pad00[0x10];
    s32 energy;
    u8 pad14[0x44 - 0x14];
} ShipType;

typedef struct NetFx {
    u8 pad00[0x988];
    s32 neg[3];
    s32 pad994;
    Q4 mat0;
    Q4 mat1;
} NetFx;

typedef struct PlayerEntry {
    u8 pad00[0xF4];
    s16 f4;
    u8 padF6[0x108 - 0xF6];
    s16 f108;
    u8 pad10A[0x1C0 - 0x10A];
} PlayerEntry;

extern u8 D_8011FCCC;
extern s16 D_80058DCC;
extern Ship *D_80115ED4;
extern PlayerEntry D_8005BDA8[];
extern ShipType *D_8011C2FC;
extern NetFx *D_8011FC9C;

s32 Ship_GetNthHardpointOfType(Ship *ship, void *type, s32 kind, s32 *out, s32 a, s32 b);
void Ship_LocalToWorldScaled(Ship *ship, s32 *in, s32 *out, s32 scale);
Ship *Ship_Create(s32 a, s32 x, s32 y, s32 z, s32 b);
void Fx_AddScreenFlash(s32 a, s32 b, s32 c);
void ApplyTransposeMatrixLV(void *m, void *in, void *out);

void Boss_FireEnergyNet(Ship *ship, s32 unused, NetState *st, s32 dist) {
    s32 big = 0;
    s32 pos[3];
    Ship *newShip;
    s32 energy;
    s32 idx;
    ShipType *t;
    NetFx *fx;
    Ship *pl;

    if (D_8011FCCC == 0) {
        PlayerEntry *e = &D_8005BDA8[D_80058DCC];
        if ((D_80115ED4->flags & 0x10000) || e->f4 || e->f108) {
            big = 1;
        } else if (dist < 0x61A9) {
            big = 1;
        }
        Ship_GetNthHardpointOfType(ship, (u8 *)D_8011C2FC + ship->data->typeIndex * 0x44, 0x15, pos, 0, 0);
        Ship_LocalToWorldScaled(ship, pos, pos, 0);
        st->pad08 = 0;
        D_8011FCCC = 1;
        newShip = Ship_Create(0, pos[0], pos[1], pos[2], 1);
        st->ship = newShip;
        newShip->mat0 = ship->mat0;
        newShip->mat1 = ship->mat1;
        st->ship->data->typeIndex = D_80115ED4->data->typeIndex;
        idx = st->ship->data->typeIndex;
        t = &D_8011C2FC[idx];
        energy = t->energy;
        if (big) {
            Fx_AddScreenFlash(0, 0x22, 0);
            energy = (energy * 6) >> 1;
        } else {
            Fx_AddScreenFlash(0, 0xFF, 0);
        }
        st->ship->data->hullB = energy;
        st->ship->data->hullA = energy;
        st->ship->data->hullC = energy;
        st->energy = energy;
        st->timer = 1000;
        st->kind = big;
        fx = D_8011FC9C;
        pl = D_80115ED4;
        fx->neg[0] = -((s16 *)&ship->mat0)[1];
        fx->neg[1] = -((s16 *)&ship->mat0)[4];
        fx->neg[2] = -((s16 *)&ship->mat0)[7];
        fx->mat0 = pl->mat0;
        fx->mat1 = pl->mat1;
        ApplyTransposeMatrixLV(&D_80115ED4->mat0, D_8011FC9C->neg, D_8011FC9C->neg);
        st->phase = 0;
    }
}
