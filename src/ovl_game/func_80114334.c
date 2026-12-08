#include "common.h"
/** Arena_PlayBoundarySound @ 0x80114334 (GAME.OVL) [confirmed]
 * If counter 8011A0F0 is > 9 plays effect 0xC2 with Snd_PlayAtPosition 800CC618 and resets it (the counter grows
 * by 1 per frame in callback 80114FF8 of viewport 0); callers Arena_DestroyProjectilesOutside and
 * Arena_HandleShipAtBoundary.
 */

void Snd_PlayAtPosition(void *, s32);
extern s32 D_8011A0F0;
void Arena_PlayBoundarySound(void *pos) {
    if (D_8011A0F0 >= 10) {
        Snd_PlayAtPosition(pos, 0xC2);
        D_8011A0F0 = 0;
    }
}
