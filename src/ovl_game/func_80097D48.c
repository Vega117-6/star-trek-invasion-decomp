#include "common.h"
/** Mission_SpawnPlayer @ 0x80097D48 (GAME.OVL) [confirmed]
 * After Mission_SpawnShip: for VALK* types loads models (Trk_LoadByIndex) and copies config into
 * 8005bdbe/8005be60.., ent+0xfc|=0x8000000, +0x100|=0x20, flags 0x20000/0x40000 and 80115ed4/ed8, Cam_Init
 * (8005b538/b5e8), copies type +0x10/+0x14<<8/+0x18/+0x1a into 8005bda8.., Weapon_SetupLoadout, 80058dca++.
 */

typedef struct Vec4 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} Vec4;

typedef struct Row {
    s32 name;
    u16 index;
    u16 pad;
    u16 *vals;
} Row;

typedef struct Table {
    Row rows[13];
} Table;

typedef struct ShipType {
    s32 name;
    u8 pad4[0xC];
    s32 f10;
    s32 f14;
    u16 f18;
    u16 f1A;
    u8 pad1C[0x11];
    u8 kind;
    u8 pad2E[0x16];
} ShipType;

typedef struct Ship {
    s32 *data;
    u8 pad4[9];
    s8 fD;
    u8 padE[0x32];
    void *cb40;
    u8 pad44[4];
    void *cb48;
    u8 pad4C[4];
    void *cb50;
    u8 pad54[0xA8];
    s32 flags;
    s32 flags2;
    s32 flags3;
} Ship;

typedef struct Player {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[2];
    s16 fE;
    u16 f10;
    u16 f12;
    s16 f14;
    s16 f16;
    Ship *ship;
    u8 pad1C[0x46];
    u16 f62;
    u8 pad64[0x1E];
    u16 f82;
    u8 pad84[0xE];
    s16 f92;
    u8 pad94[0x22];
    s16 viewIdx;
    u16 stats[9];
    u8 padCA[0xF6];
} Player;

typedef struct MissionObj {
    u8 pad[0x1A];
    u8 shipType;
    u8 pad2[9];
} MissionObj;

void Cam_ApplySavedStates(void);
void Cam_Init(Ship *ship, u8 *cam, s32 flags);
void Cam_SetViewMode(u8 *cam, Player *p, s16 a, s16 b);
void Math_CopyVector(Vec4 *src, u8 *dst);
Ship *Mission_SpawnShip(MissionObj *obj);
void Obj_SetEngineMeshTargetMode(Ship *ship, s32 mode);
Ship *Ship_Create(s16 a, s32 b, s32 c, s32 d, s32 e);
s16 Trk_LoadByIndex(u16 index, s32 flag);
void Weapon_SetupLoadout(s16 slot);
s32 strcmp(s32 a, s32 b);
void Callback_Nop(void);
void func_80039294(void);
void Player_DrawShip(void);
void Player_OnShipDestroyed(void);

extern volatile s32 D_80056A8C;
extern s16 D_80058DCA[];
extern u8 D_8005B538[];
extern u8 D_8005B570[];
extern u8 D_8005B5E8[];
extern Player D_8005BDA8[];
extern Vec4 D_8006C678;
extern Vec4 D_8006C688;
extern Table D_8006C6F8;
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;
extern ShipType *D_8011C2FC;
extern ShipType *D_8011C548[];
extern s16 D_8011DAF6;
extern u8 *D_80058C98;

void Mission_SpawnPlayer(MissionObj *arg0) {
    Vec4 camPos;
    Vec4 camPos2;
    Table tbl;
    s32 i;
    s32 one;
    s32 off;
    ShipType *st;
    Player *p;
    Row *row;
    Ship *ship;
    s32 fc;
    s32 f3;
    s32 fa;
    s32 fb;
    u8 *cam;
    u8 kind;

    camPos = D_8006C678;
    camPos2 = D_8006C688;
    tbl = D_8006C6F8;
    st = &D_8011C2FC[arg0->shipType];
    p = &D_8005BDA8[D_80058DCA[0]];
    i = 0;
    one = 1;
    off = 0;
    for (; i < 13; i++) {
        row = (Row *)((u8 *)&tbl + off);
        if (strcmp(row->name, st->name) == 0) {
            if (p->f16 == 0) {
                D_80056A8C = one;
                p->f16 = Trk_LoadByIndex(row->index, 1);
                p->ship = Ship_Create(p->f16, 0, 0, 0, one);
                p->ship->flags3 |= 0x100000;
                p->ship->cb40 = Callback_Nop;
                p->ship->cb48 = func_80039294;
                *p->ship->data = 0x3E8;
                p->ship->flags &= ~0x40;
                Obj_SetEngineMeshTargetMode(p->ship, i);
            }
            p->stats[0] = row->vals[0];
            p->stats[1] = row->vals[1];
            p->stats[2] = row->vals[2];
            p->stats[3] = row->vals[3];
            p->stats[4] = row->vals[4];
            p->stats[5] = row->vals[5];
            p->stats[6] = row->vals[6];
            p->stats[7] = row->vals[7];
            p->stats[8] = row->vals[8];
            p->f82 = row->vals[9];
            p->f62 = row->vals[10];
        }
        off += 12;
    }
    ship = Mission_SpawnShip(arg0);
    ship->cb48 = Callback_Nop;
    ship->cb40 = Player_DrawShip;
    ship->cb50 = Player_OnShipDestroyed;
    ship->fD = -2;
    fc = ship->flags | 0x08000000;
    ship->flags = fc;
    if (fc & 0x40) {
        ship->flags = fc ^ 0x40;
    }
    ship->flags2 |= 0x20;
    D_8011C548[D_80058DCA[0]] = st;
    if (D_80058DCA[0] == 0) {
        D_80115ED4 = ship;
        cam = D_8005B538;
        fa = ship->flags;
        fb = ship->flags3;
        fa |= 0x20000;
        fb |= 0x10000000;
        ship->flags = fa;
        ship->flags3 = fb;
        Cam_Init(ship, cam, fb);
        D_80058C98 = cam;
        Math_CopyVector(&camPos, cam + 0x38);
    } else {
        D_80115ED8 = ship;
        cam = D_8005B5E8;
        fc = ship->flags | 0x40000;
        f3 = ship->flags3 | 0x20000000;
        ship->flags = fc;
        ship->flags3 = f3;
        Cam_Init(ship, cam, f3);
        if (D_8011DAF6 != 0) {
            D_80115ED4->flags |= 0x4000;
            D_80115ED8->flags |= 0x4000;
        }
        Math_CopyVector(&camPos, cam + 0x38);
    }
    p->f0 = st->f10;
    p->f8 = st->f14 << 8;
    p->f10 = st->f18;
    p->f12 = st->f1A;
    if (st->kind == 5 || st->kind == 6 || st->kind == 2) {
        p->f92 = 1;
    } else {
        p->f92 = 0;
    }
    Weapon_SetupLoadout(D_80058DCA[0]);
    D_80058DCA[0]++;
    if (D_80058DCA[0] == 2) {
        Math_CopyVector(&camPos2, D_8005B570);
        Math_CopyVector(&camPos2, D_8005B570 + 0xB0);
    }
    Cam_SetViewMode(D_8005B538 + p->viewIdx * 0xB0, p, D_80058DCA[p->viewIdx + 31], p->fE);
    Cam_ApplySavedStates();
}
