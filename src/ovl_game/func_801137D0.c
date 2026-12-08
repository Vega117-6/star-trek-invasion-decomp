#include "common.h"
/** Ai_IsFrontClearOfCapitalShips @ 0x801137D0 (GAME.OVL) [confirmed]
 * Ship_CollectInFrontCone(ship, 80059AD8, 500000, 2000): returns 0 if one of the ships in the cone has
 * +0xFC&0x100000 (capital), otherwise 1. Callers Ai_TryArmCloakAttack and Ai_UpdateCloakAttack.
 */

typedef struct ShipState {
    u8 pad0[0xFC];
    s32 flags;
} ShipState;

typedef struct ShipEntry {
    ShipState *ship;
    s32 unused;
} ShipEntry;

extern s32 Ship_CollectInFrontCone(void *self, ShipEntry *ships, s32 range, s32 angle);
extern ShipEntry D_80059AD8[];

s32 Ai_IsFrontClearOfCapitalShips(void *self) {
    ShipEntry *entry;
    s32 count;

    count = Ship_CollectInFrontCone(self, D_80059AD8, 0x7A120, 0x7D0);
    if (count != 0) {
        count--;
        entry = D_80059AD8;
        while (count != -1) {
            if ((entry++)->ship->flags & 0x100000) {
                return 0;
            }
            count--;
        }
    }
    return 1;
}
