/** Versus_PlacePlayerShip @ 0x800C9AA0 (GAME.OVL) [confirmed]
 * Read in part: chooses a random position between 0x8011DADC and 0x8011DAE0, repeats while
 * Versus_IsSpawnPointBlocked is false, random orientation, updates the camera; also called by
 * Versus_SetArenaRadius.
 */
#include "common.h"

typedef struct Ship {
    u8 pad00[0x14];
    s32 pos[3];          /* 0x14 */
    u8 pad20[0xFC - 0x20];
    u32 flags;           /* 0xFC */
    u8 pad100[4];
    u32 flags2;          /* 0x104 */
    u8 pad108[4];
    s16 mtx[0x10];       /* 0x10C */
    u8 pad12C[0x140 - 0x12C];
    s32 color;           /* 0x140 */
} Ship;

typedef struct SpawnArea {
    s32 x, y, z;
    u8 pad[0x1C - 0xC];
    s32 randMin;
    s32 randMax;
} SpawnArea;

extern Ship *g_PlayerShips;
extern Ship *D_80115ED8;
extern SpawnArea D_8011DAC0;
extern s32 D_8005B580[];
extern s32 D_8005B584[];
extern s32 D_8005B588[];

void Fx_ResetSparkTrails(void);
s32 Math_RandRangeSigned(s32, s32);
s32 Math_RandRange(s32, s32);
s32 Versus_IsSpawnPointBlocked(Ship *);
void Math_SetIdentityMatrix(void *);
void Math_RotateMatrixYXZ(void *, s32, s32, s32);
void Math_OrthonormalizeMatrix(void *);

void Versus_PlacePlayerShip(Ship *ship, s32 index) {
    s32 blocked;
    s16 *m;
    s32 rx, ry;
    SpawnArea *area;
    s32 off;

    Fx_ResetSparkTrails();
    ship->flags |= 0x40008000;
    ship->flags2 &= ~0x100;
    g_PlayerShips->flags &= 0xFF7FFFFF;
    D_80115ED8->flags &= 0xFF7FFFFF;
    ship->color = 0xFFA0A0;
    blocked = 1;
    area = &D_8011DAC0;
    do {
        ship->pos[0] = area->x;
        ship->pos[1] = area->y;
        ship->pos[2] = area->z;
        ship->pos[0] += Math_RandRangeSigned(area->randMin, area->randMax);
        ship->pos[1] += Math_RandRangeSigned(area->randMin, area->randMax);
        ship->pos[2] += Math_RandRangeSigned(area->randMin, area->randMax);
        if (Versus_IsSpawnPointBlocked(ship) == 0) {
            blocked = rx = 0;
        }
    } while (blocked != 0);
    m = ship->mtx;
    Math_SetIdentityMatrix(m);
    rx = Math_RandRange(0, 0xFFF);
    ry = Math_RandRange(0, 0xFFF);
    Math_RotateMatrixYXZ(m, rx, ry, Math_RandRange(0, 0xFFF));
    Math_OrthonormalizeMatrix(m);
    off = index * 0x2C;
    D_8005B580[off] = -m[1];
    D_8005B584[off] = -m[4];
    D_8005B588[off] = -m[7];
}
