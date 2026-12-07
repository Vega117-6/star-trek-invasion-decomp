#include "common.h"

typedef struct { u8 pad0[0x14]; s32 pos[3]; u8 pad20[0xC]; s32 vel[3]; } ArenaShip;
typedef struct { u8 pad0[0x54]; s32 center[4]; s32 radius; } ArenaInfo;
extern s16 D_80058DCC;
extern ArenaShip *D_80115ED4;
extern ArenaShip *D_80115ED8;
extern ArenaInfo *D_80121198;
extern s32 D_8011A0F0;
void Arena_DrawBoundaryWall(s32 side, s32 radius, s32 *center);
void Arena_DestroyProjectilesOutside(s32 radius, s32 *center);
void Arena_HandleShipAtBoundary(ArenaShip *ship);

void func_80114FF8(void)
{
    ArenaShip *ship;
    ArenaInfo *arena;
    s32 *center;
    s32 margin;

    if (D_80058DCC == 0) {
        ship = D_80115ED4;
    } else {
        ship = D_80115ED8;
    }
    arena = D_80121198;
    center = arena->center;
    Arena_DrawBoundaryWall(0, arena->radius, center);
    Arena_DrawBoundaryWall(1, arena->radius, center);
    Arena_DrawBoundaryWall(2, arena->radius, center);
    if (D_80058DCC == 0) {
        Arena_DestroyProjectilesOutside(arena->radius, center);
        D_8011A0F0++;
    }
    margin = arena->radius - 2000;
    if (ship->pos[0] < center[0] - margin) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[0] += 0x1000;
    } else if (center[0] + margin < ship->pos[0]) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[0] -= 0x1000;
    }
    if (ship->pos[1] < center[1] - margin) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[1] += 0x1000;
    } else if (center[1] + margin < ship->pos[1]) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[1] -= 0x1000;
    }
    if (ship->pos[2] < center[2] - margin) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[2] += 0x1000;
    } else if (center[2] + margin < ship->pos[2]) {
        Arena_HandleShipAtBoundary(ship);
        ship->vel[2] -= 0x1000;
    }
}
