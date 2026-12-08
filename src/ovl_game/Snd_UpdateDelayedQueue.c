#include "common.h"
/** Snd_UpdateDelayedQueue @ 0x800CC748 (GAME.OVL) [confirmed]
 * Read: for queue entries with an expired frame calls Snd_PlayAtPosition (and Snd_Play if there is a second id)
 * and empties them; called by Snd_UpdatePlayerEngine.
 */

extern s32 D_8011DB28;
extern s32 D_800569BC;
typedef struct { s32 time; s16 sound; s16 flag; s32 pos[4]; } Delayed;
extern Delayed D_8011DB30[];
void Snd_PlayAtPosition(void *, s16);
void Snd_Play(s16, s32);

void Snd_UpdateDelayedQueue(void) {
    s32 i;
    Delayed *e;
    if (D_8011DB28 != 0) {
        e = D_8011DB30;
        for (i = 0; i < 0x14; i++, e++) {
            if (e->sound != 0 && e->time <= D_800569BC) {
                Snd_PlayAtPosition(e->pos, e->sound);
                if (e->flag != 0) {
                    Snd_Play(e->sound, 0xF);
                }
                e->sound = 0;
                D_8011DB28 -= 1;
            }
        }
    }
}
