#include "common.h"
/** Script_AllocThread @ 0x8009D604 (GAME.OVL) [confirmed]
 * Scans the pool 8011c710 (step 0x98) for the first thread with null pc +0x10, sets its stack pointer *thread =
 * thread+0x2c and returns it; does not check the pool end (the limit is in Script_StartThread).
 */

typedef struct { void *sp; u8 pad[0xC]; s32 active; u8 pad2[0x18]; s32 stack[27]; } Thread;
extern Thread *D_80116144;
Thread *Script_AllocThread(void) {
    Thread *t;
    t = D_80116144;
    while (t->active != 0) {
        t++;
    }
    t->sp = t->stack;
    return t;
}
