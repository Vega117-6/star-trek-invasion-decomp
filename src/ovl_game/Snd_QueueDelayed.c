#include "common.h"
/** Snd_QueueDelayed @ 0x800CC6B4 (GAME.OVL) [confirmed]
 * Read in part: inserts into a queue of 20 entries (0x8011DB30, step 0x18) the id, position and frame 0x800569BC
 * + delay; called by Snd_PlayExplosion.
 */

typedef struct Quad {
    s32 w[4];
} Quad;

typedef struct Timer {
    s32 expire;
    s16 active;
    s16 kind;
    Quad data;
} Timer;

extern Timer D_8011DB30[];
extern s32 D_8011DB28;
extern s32 D_800569BC;

void Snd_QueueDelayed(s32 arg0, s16 arg1, Quad *arg2, s16 arg3) {
    Timer *t = D_8011DB30;
    s32 i;

    for (i = 0; i < 0x14; i++, t++) {
        if (t->active == 0) {
            t->expire = D_800569BC + arg0;
            t->active = arg1;
            t->data = *arg2;
            t->kind = arg3;
            D_8011DB28 += 1;
            return;
        }
    }
}
