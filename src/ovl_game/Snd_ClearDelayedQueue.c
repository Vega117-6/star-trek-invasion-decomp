#include "common.h"
/** Snd_ClearDelayedQueue @ 0x800CC810 (GAME.OVL) [confirmed]
 * Read: zeroes the state of the 20 queue entries (0x8011DB30) and the counter 0x8011DB28; called by
 * Snd_InitGameAudio.
 */

typedef struct { s32 a; s16 active; u8 pad[18]; } DelayedSound;
extern s32 D_8011DB28;
extern DelayedSound D_8011DB30[];
void Snd_ClearDelayedQueue(void) {
    DelayedSound *p;
    s32 i;
    p = D_8011DB30;
    for (i = 19; i >= 0; i--) {
        p->active = 0;
        p++;
    }
    D_8011DB28 = 0;
}
