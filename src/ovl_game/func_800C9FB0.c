/** Versus_StartNextRound @ 0x800C9FB0 (GAME.OVL) [confirmed]
 * Read: state 0, 0x8011DAF2=60, round++, Versus_PlacePlayerShip and Versus_ResetPlayerShip for the two players;
 * no direct caller (object callback).
 */
#include "common.h"

extern void Versus_PlacePlayerShip(s32, s32);
extern void Versus_ResetPlayerShip(s32, s32);
extern u8 D_8005BE72[];
extern s32 D_80115ED4;
extern s32 D_80115ED8;
extern u16 D_8011DAE4;
extern s16 D_8011DAF0;
extern s16 D_8011DAF2;

void Versus_StartNextRound(void) {
    s32 offset;

    D_8011DAF0 = 0;
    D_8011DAF2 = 0x3C;
    D_8011DAE4 += 1;
    Versus_PlacePlayerShip(D_80115ED4, 0);
    Versus_PlacePlayerShip(D_80115ED8, 1);
    Versus_ResetPlayerShip(D_80115ED4, 0);
    Versus_ResetPlayerShip(D_80115ED8, 1);
    for (offset = 0x1C0; offset >= 0; offset -= 0x1C0) {
        *(s16 *)(D_8005BE72 + offset) = 0;
    }
}
