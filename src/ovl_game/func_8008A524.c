#include "common.h"
/** Backdrop_Spawn @ 0x8008A524 (GAME.OVL) [confirmed]
 * Handler of Script_Cmd_SpawnBackdropObject (cmd 10) for categories type 3/10: Ship_Create at (camera->object
 * direction)*distance (table 8006c5e0 minus 0x3a728 for cat.3, fixed 0x336a8 for cat.10), callbacks
 * Backdrop_UpdateBillboard/Destroy, G4 halo and optional ring. Backdrop_ prefix like its siblings.
 */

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

extern Table8 D_8006C5E0;
extern Table8 D_8006C600;
extern ModelEntry *D_8011C2FC;
extern Camera *D_80058C98;
extern s16 D_80058DCA[];

s32 Mission_FindModel(s32);
void Math_NormalizeVector(s32 *, s32 *);
Ship *Ship_Create(s32, s32, s32, s32, s32);
void Ai_InitOrderQueue(Ship *);
void *Backdrop_CreateHaloPrims(s32);
void *Backdrop_CreateRingPrims(Ship *, s32, s32);
void Backdrop_Destroy();
void Backdrop_UpdateBillboard();
void func_8008ABDC();

void Backdrop_Spawn(BackdropObj *obj, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 vec[3];
    Table8 table;
    ModelEntry *entry;
    s32 model;
    s32 dist;
    s32 zero;
    Ship *ship;
    BackdropData *bd;

    zero = 0;
    table = D_8006C5E0;
    entry = &D_8011C2FC[obj->type];
    model = Mission_FindModel(entry->model);
    vec[0] = obj->x - D_80058C98->x;
    vec[1] = obj->y - D_80058C98->y;
    vec[2] = obj->z - D_80058C98->z;
    Math_NormalizeVector(vec, vec);
    if (entry->kind == 3) {
        dist = table.v[arg3] - 0x3A728;
        arg3 = 15;
    } else {
        dist = 0x336A8;
        arg3 += 9;
    }
    if (dist < 0) {
        dist = zero;
    }
    ship = Ship_Create(model, vec[0] * dist, vec[1] * dist, vec[2] * dist, 1);
    ship->destroy = Backdrop_Destroy;
    ship->info->owner = obj;
    Ai_InitOrderQueue(ship);
    obj->ship = ship;
    obj->flags |= 4;
    ship->update = Backdrop_UpdateBillboard;
    ship->update2 = func_8008ABDC;
    ship->lod = arg3;
    if (arg3 == 0) {
        ship->lod = -1;
    }
    ship->bd.f0 = 0;
    ship->bd.f4 = arg1;
    ship->bd.f8 = 0;
    ship->bd.fC = 0;
    ship->bd.f10 = 0x100;
    ship->bd.f14 = arg6;
    ship->bd.f18 = arg7;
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
    if (arg4 != 0) {
        bd->ring0 = Backdrop_CreateRingPrims(ship, arg4, arg5);
        if (D_80058DCA[0] >= 2) {
            bd->ring1 = Backdrop_CreateRingPrims(ship, arg4, arg5);
        } else {
            bd->ring1 = 0;
        }
    }
}
