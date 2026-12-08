#include "common.h"
/** Script_Cmd_Delay @ 0x800A240C (GAME.OVL) [confirmed]
 * Cmd 37, 2 args: thread delay +0x94 = a0*30 + a1*3 frames, returns 0 (suspends). a0 seconds, a1 tenths of a
 * second (a1=5 -> 0.5 s). 549 uses in 34 DSMs (a0=0 x423; a1: 5 x182, 1 x152).
 */

typedef struct { u8 pad[0x94]; s32 wait; } Thread;
extern Thread *D_8011D578;
s32 Script_Cmd_Delay(s32 unused, s32 *args) {
    s32 sec;
    s32 frames;
    sec = *args;
    args++;
    frames = *args;
    D_8011D578->wait = sec * 30 + frames * 3;
    return 0;
}
