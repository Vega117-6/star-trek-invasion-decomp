/** Arena_HandleShipAtBoundary @ 0x80114F70 (GAME.OVL) [confirmed]
 * Called 6 times by callback 80114FF8 (once per face, when the player ship exceeds half-side-2000 on the axis):
 * if ShipExt+0x2C > 90000 rumbles the pad (Pad_RumbleOnImpact) and plays sound, then Player_ResetThrust, zeroes
 * ShipExt+0x2C and Fx_SpawnSparkBurst 0x14 sparks.
 */
#include "common.h"

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
s32 Arena_PlayBoundarySound(void *);            /* extern */
s32 Fx_SpawnSparkBurst(void *, s32, s32, s32, s32); /* extern */
s32 Pad_RumbleOnImpact();                       /* extern */
s32 Player_CancelManeuvers(s16);                /* extern */
extern s16 D_80058DCC;

void Arena_HandleShipAtBoundary(void **arg0) {
    if (M2C_FIELD(*arg0, s32 *, 0x2C) > 0x15F90) {
        Pad_RumbleOnImpact();
        Arena_PlayBoundarySound((u8 *)arg0 + 0x14);
    }
    Player_CancelManeuvers(D_80058DCC);
    M2C_FIELD(*arg0, s32 *, 0x2C) = 0;
    Fx_SpawnSparkBurst((u8 *)arg0 + 0x14, 0x14, 0x80, -1, 0xF);
}
