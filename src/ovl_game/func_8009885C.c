#include "common.h"
/** Ai_UpdateIdle @ 0x8009885C (GAME.OVL) [confirmed]
 * Rest update: Ai_MoveShip(ship,0) while ext+0x2C != ext+0x28 (deceleration to zero speed), then obj+0x48 =
 * 0x80030514 (no action). Installed by Ai_FinishOrder with an empty queue and by Ai_OrderReleaseShips.
 */

void Ai_MoveShip(void *, s32);
extern s32 Callback_Nop;
void Ai_UpdateIdle(void *ship) {
    s32 *ext;
    Ai_MoveShip(ship, 0);
    ext = *(s32 **)ship;
    if (ext[0x2C / 4] == ext[0x28 / 4]) {
        ((void **)ship)[0x48 / 4] = &Callback_Nop;
    }
}
