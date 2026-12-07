/** Mission_SpawnVortexObject @ 0x8008F258 (GAME.OVL) [confirmed]
 * Script_Cmd_SpawnVortex (cmd 68, 6 args): Ship_Create at ~0x302 from player position toward the object, 3 rings
 * of 33 points (radii 80115f6c/70/74, 0x108 bytes), arg1/arg2 enable models 0xca/0xcb, arg3/arg4 in +0x58/+0x5c;
 * direction in 80058da4, which Player_MoveShip uses to turn the ship toward the vortex.
 */
#include "common.h"

typedef struct Pt16 {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} Pt16;

typedef struct ShipType {
    s32 model;
    u8 pad4[6];
    u16 kind;
    u8 padC[0x44 - 0xC];
} ShipType;

typedef struct VortexSpawn {
    u8 pad0[8];
    s32 x;
    s32 y;
    s32 z;
    u8 pad14[6];
    u8 type;
    u8 pad1B;
    void *ship;
} VortexSpawn;

typedef struct PlayerPos {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} PlayerPos;

typedef struct ShipHead {
    u8 pad0[0x50];
    void *owner;
} ShipHead;

typedef struct VortexSub {
    u8 pad0[0x18];
    s16 trackA;
    s16 trackB;
    s32 f1C;
    s32 f20;
    s32 f24;
    s16 s28;
    s16 s2A;
    s16 s2C;
    u8 pad2E[2];
    s32 enableA;
    s32 enableB;
    u8 pad38[0xA];
    s16 f42;
} VortexSub;

typedef struct VortexShip {
    ShipHead *head;
    u8 pad4[0x3C];
    void *update;
    u8 pad40[8];
    void *destroy;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;
    Pt16 *ringA;
    Pt16 *ringB;
    Pt16 *ringC;
    u8 pad6C[0x82 - 0x6C];
    u16 kind;
    s32 f84;
    s32 f88;
    void *buffer;
    s16 f90;
    s16 f92;
    s16 f94;
    u8 pad96[0xBC - 0x96];
    s16 f_BC;
    u8 padBE[0x10C - 0xBE];
    u8 matrix[0x54];
    s16 f160;
} VortexShip;

typedef struct Z20 {
    u8 pad0[0xE];
    u16 v;
} Z20;

typedef struct Q8 {
    struct {
        u8 pad0[0x20];
        Z20 *z;
    } *p;
    s32 q;
} Q8;

typedef struct R64 {
    s16 idx;
    u8 pad[0x62];
} R64;

extern void Math_MatrixFromDirection(void *, s32 *);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void *Mem_Alloc(s32);
extern void Mem_Free(void *);
extern s32 Mission_FindModel(s32);
extern void *Res_Load(s32, s32, s32);
extern VortexShip *Ship_Create(s32, s32, s32, s32, s32);
extern s16 Trk_LoadByIndex(s32, s32);
extern void VectorNormal(s32 *, s32 *);
extern void memcpy(void *, void *, s32);
extern s32 rcos(s32);
extern s32 rsin(s32);
extern s32 D_80058DA4[];
extern s32 D_80058DA8[];
extern s32 D_80058DAC[];
extern void *D_80058DB4[];
extern s16 D_8005C370[];
extern Q8 D_8005C4D8[];
extern R64 D_8005C9F8[];
extern s32 D_80115F6C;
extern s32 D_80115F70;
extern s32 D_80115F74;
extern void Mission_DestroyVortexObject(void);
extern void func_8008F6C8(void);
extern PlayerPos *D_80115ED4;
extern ShipType *D_8011C2FC;

void Mission_SpawnVortexObject(VortexSpawn *spawn, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 v[3];
    ShipType *type;
    VortexShip *ship;
    VortexSub *sub;
    Pt16 *ringA;
    Pt16 *ringB;
    Pt16 *ringC;
    void *buf;
    void *res;
    s32 model;
    s32 i;
    s32 angle;
    Z20 *z;
    s32 w;
    s32 pz;
    s32 nz;
    s32 t;

    type = &D_8011C2FC[spawn->type];
    model = Mission_FindModel(type->model);
    v[0] = spawn->x - D_80115ED4->x;
    v[1] = spawn->y - D_80115ED4->y;
    v[2] = spawn->z - D_80115ED4->z;
    Math_NormalizeVector(v, v);
    v[0] = (v[0] * 0x302) >> 12;
    v[1] = (v[1] * 0x302) >> 12;
    v[2] = (v[2] * 0x302) >> 12;
    ship = Ship_Create(model, v[0], v[1], v[2], 1);
    ship->update = func_8008F6C8;
    ship->destroy = Mission_DestroyVortexObject;
    ship->head->owner = spawn;
    spawn->ship = ship;
    ship->kind = type->kind;
    sub = (VortexSub *)((u8 *)ship + 0x54);
    ship->buffer = 0;
    ship->f_BC = arg5;
    if ((s16)ship->kind == 0x10) {
        res = Res_Load(0x12F, 0, 0);
        buf = Mem_Alloc(0x8004);
        ship->buffer = buf;
        memcpy(buf, res, 0x8000);
        Mem_Free(res);
        z = D_8005C4D8[D_8005C9F8[ship->f160].idx].p->z;
        w = z->v;
        ship->f94 = 0;
        ship->f90 = (w & 0x3F) * 16;
        ship->f92 = (w >> 6) & 0x1FF;
    }
    v[0] = -v[0];
    v[1] = -v[1];
    v[2] = -v[2];
    VectorNormal(v, v);
    Math_MatrixFromDirection(ship->matrix, v);
    ship->f54 = D_8005C370[0];
    ship->f58 = arg3;
    ship->f5C = arg4;
    ship->f84 = arg1;
    ship->f88 = arg2;
    ringA = Mem_Alloc(0x108);
    ringB = Mem_Alloc(0x108);
    ringC = Mem_Alloc(0x108);
    ship->ringA = ringA;
    ship->ringB = ringB;
    ship->ringC = ringC;
    angle = 0;
    for (i = 0; i < 0x21; i++) {
        ringA[i].x = (D_80115F6C * rsin(angle)) >> 12;
        t = D_80115F6C * rcos(angle);
        ringA[i].z = 0;
        ringA[i].y = t >> 12;
        ringB[i].x = (D_80115F70 * rsin(angle)) >> 12;
        t = D_80115F70 * rcos(angle);
        ringB[i].z = 0;
        ringB[i].y = t >> 12;
        ringC[i].x = (D_80115F74 * rsin(angle)) >> 12;
        t = D_80115F74 * rcos(angle);
        angle += 0x80;
        ringC[i].z = 0;
        ringC[i].y = t >> 12;
    }
    D_80058DB4[0] = ship;
    D_80058DA4[0] = v[0];
    D_80058DA8[0] = v[1];
    D_80058DAC[0] = v[2];
    if (sub->enableA != 0) {
        sub->trackA = Trk_LoadByIndex(0xCA, 1);
    }
    if (sub->enableB != 0) {
        sub->trackB = Trk_LoadByIndex(0xCB, 1);
        sub->f1C = 0;
        sub->f20 = 0;
        sub->f24 = 0;
        sub->s28 = 0x80;
        sub->s2A = 0x80;
        sub->s2C = 0x80;
    }
    sub->f42 = 0;
}
