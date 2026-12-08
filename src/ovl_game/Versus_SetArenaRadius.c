#include "common.h"
/** Versus_SetArenaRadius @ 0x800CB014 (GAME.OVL) [confirmed]
 * Read: spawn radius 0x8011DAE0 = half of param_2 (min 100000), repositions the players and
 * Arena_CreateBoundary; called by Script_Cmd_SetArenaBoundary.
 */

extern s32 D_8011DAE0[];
extern s32 D_80115ED4;
extern s32 D_80115ED8;

void Versus_PlacePlayerShip(s32 ship, s32 slot);
void Arena_CreateBoundary(s32 a, s32 b);

void Versus_SetArenaRadius(s32 arg0, s32 arg1) {
    s32 *radius;
    s32 temp_v1;

    radius = D_8011DAE0;
    temp_v1 = arg1 - (arg1 >> 1);
    radius[0] = temp_v1;
    if (temp_v1 <= 0x1869F) {
        radius[0] = 0x186A0;
    }
    if (D_80115ED4 != 0) {
        Versus_PlacePlayerShip(D_80115ED4, 0);
    }
    if (D_80115ED8 != 0) {
        Versus_PlacePlayerShip(D_80115ED8, 1);
    }
    Arena_CreateBoundary(arg0, arg1);
}
