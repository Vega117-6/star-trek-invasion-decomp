#include "common.h"
/** Script_FindTimer @ 0x800971C4 (GAME.OVL) [confirmed]
 * Scans the timer table 80116140 (step 0x10, 16 entries, filled with 0xFF by Script_Init) and returns the entry
 * whose short +0xa == id (a0); only caller Script_StepThread (id = thread+0x8c). No end-of-table check.
 */

typedef struct { u8 pad[10]; u16 id; u8 pad2[4]; } Timer;
extern Timer *D_80116140;
Timer *Script_FindTimer(u16 id) {
    Timer *t;
    t = D_80116140;
    while (t != NULL) {
        if (t->id == id) {
            break;
        }
        t++;
    }
    return t;
}
