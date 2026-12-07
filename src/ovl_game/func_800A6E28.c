/** Ai_OrderWarpOut @ 0x800A6E28 (GAME.OVL) [confirmed]
 * Handler for type 5: obj+0x104 |= 0x40000 and Ship_StartWarpOut(ship, speed = sqrt(|pos - previous pos
 * (+0x20)|^2), arg1, arg2).
 */
#include "common.h"

s32 Math_Sqrt(s32 v);
void Ship_StartWarpOut(void *ship, s32 dist, s32 a2, s32 a3);

void Ai_OrderWarpOut(void *arg0) {
    s32 *ship;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 dist;
    s32 p3;
    s32 p2;

    p2 = *(s32 *)((u8 *)arg0 + 8);
    p3 = *(s32 *)((u8 *)arg0 + 0xC);
    ship = *(s32 **)(*(u8 **)((u8 *)arg0 + 4) + 0x1C);
    if (ship != NULL && *(s8 *)((u8 *)ship + 0xC) != 0) {
        dx = ship[5] - ship[8];
        dy = ship[6] - ship[9];
        dz = ship[7] - ship[10];
        ship[0x104 / 4] |= 0x40000;
        dist = Math_Sqrt(dx * dx + dy * dy + dz * dz);
        Ship_StartWarpOut(ship, dist, p2, p3);
    }
}
