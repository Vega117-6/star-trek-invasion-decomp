/** Backdrop_SpawnClass9 @ 0x8008A7FC (GAME.OVL) [confirmed]
 * Variant for category type 9 (Script_Cmd_SpawnBackdropObject 800a0f64: used if +0xa==9): distance = table
 * 8006c600[arg3] minus 0x3a728 (min 0), scale +0xd=0x10 (0xf if arg3==0), +0x5c=1 if arg3<3 else 2; G4 halo
 * without rings. Renamed for consistency with Backdrop_Spawn.
 */
#include "common.h"

typedef struct { s32 v[8]; } Table8;

typedef struct {
    u8 pad0[0x8];
    s32 x, y, z;
} Camera;

typedef struct {
    u8 pad0[0x8];
    s32 x, y, z;
    u8 pad14[0x1A - 0x14];
    u8 type;
    u8 pad1B[0x1C - 0x1B];
    void *ship;
    u8 flags;
} BackdropObj;

typedef struct {
    s32 model;
    u8 pad4[0xA - 0x4];
    s16 kind;
    u8 padC[0x44 - 0xC];
} ModelEntry;

typedef struct {
    u8 pad0[0x50];
    void *owner;
} ShipInfo;

typedef struct {
    s32 f0, f4, f8, fC, f10, f14, f18, f1C;
    void *halo0, *halo1, *ring0, *ring1;
    s32 scaleX, scaleY;
} BackdropData;

typedef struct {
    ShipInfo *info;
    u8 pad4[0xD - 0x4];
    s8 lod;
    u8 padE[0x40 - 0xE];
    void *update2;
    u8 pad44[0x48 - 0x44];
    void *update;
    void *destroy;
    s32 f50;
    BackdropData bd;
} Ship;

extern Table8 D_8006C600;
extern ModelEntry *D_8011C2FC;
extern Camera *D_80058C98;
extern s16 D_80058DCA[];

s32 Mission_FindModel(s32);
void Math_NormalizeVector(s32 *, s32 *);
Ship *Ship_Create(s32, s32, s32, s32, s32);
void Ai_InitOrderQueue(Ship *);
void *Backdrop_CreateHaloPrims(s32);
void Backdrop_Destroy();
void Backdrop_UpdateBillboard();
void func_8008ABDC();

void Backdrop_SpawnClass9(BackdropObj *obj, s32 arg1, s32 arg2, s32 arg3)
{
    s32 vec[3];
    Table8 table;
    s32 model;
    ModelEntry *entry;
    s32 dist;
    s32 zero;
    Ship *ship;
    BackdropData *bd;

    zero = 0;
    table = D_8006C600;
    entry = &D_8011C2FC[obj->type];
    model = Mission_FindModel(entry->model);
    vec[0] = obj->x - D_80058C98->x;
    vec[1] = obj->y - D_80058C98->y;
    vec[2] = obj->z - D_80058C98->z;
    Math_NormalizeVector(vec, vec);
    dist = table.v[arg3] - 0x3A728;
    if (dist < 0) {
        dist = 0;
        ship = 0;
    }
    ship = Ship_Create(model, vec[0] * dist, vec[1] * dist, vec[2] * dist, 1);
    ship->info->owner = obj;
    Ai_InitOrderQueue(ship);
    obj->ship = ship;
    obj->flags |= 4;
    ship->update2 = func_8008ABDC;
    ship->update = Backdrop_UpdateBillboard;
    ship->destroy = Backdrop_Destroy;
    ship->bd.f0 = 0xFF;
    ship->bd.f4 = arg1;
    ship->bd.f1C = 1;
    ship->bd.halo0 = Backdrop_CreateHaloPrims(arg2);
    bd = &ship->bd;
    if (D_80058DCA[0] >= 2) {
        bd->halo1 = Backdrop_CreateHaloPrims(arg2);
    } else {
        bd->halo1 = 0;
    }
    bd->scaleX = 0x100;
    bd->scaleY = 0x100;
    bd->ring0 = 0;
    bd->ring1 = 0;
    if (arg3 >= 3) {
        bd->f8 = 2;
    } else {
        bd->f8 = 1;
    }
    ship->lod = 16;
    if (arg3 == 0) {
        ship->lod = 15;
    }
}
