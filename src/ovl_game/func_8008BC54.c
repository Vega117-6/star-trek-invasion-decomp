#include "common.h"
/** Tractor_ReleasePlayerHoldOn @ 0x8008BC54 (GAME.OVL) [confirmed]
 * Scans players (DAT_80058dca) structures at 8011e1d0 step 200: if +0x5c is active and +0x18 (held object)
 * equals param_1, calls Tractor_Release.
 */

typedef struct TractorSlot {
    s32 owner;
    u8 pad04[0x14];
    s32 target;
    u8 pad1C[0x40];
    s16 active;
    u8 pad5E[0xC8 - 0x5E];
} TractorSlot;

void Tractor_Release(s32 owner, s32 targetData, TractorSlot *slot);
extern s16 D_80058DCA;
extern TractorSlot D_8011E1D0[];
void Tractor_ReleasePlayerHoldOn(s32 player) {
    TractorSlot *slot;
    s32 i;

    for (i = 0; i < D_80058DCA; i++) {
        slot = &D_8011E1D0[i];
        if (slot->active != 0) {
            if (slot->target == player) {
                Tractor_Release(slot->owner, slot->target + 0x14, slot);
            }
        }
    }
}
