/** Script_Cmd_PlayVoice @ 0x800A1BF0 (GAME.OVL) [confirmed]
 * Command 23 (1 arg): Voice_Queue(word of 0x80058e1c[arg]); the voice is ignored if 80066626 (mission end) or
 * the queue is full (5). 312 uses/32 files (arg 1..254, most frequent 85).
 */
#include "common.h"

void Voice_Queue(s32);
extern u16 D_80058E1C[64];
s32 Script_Cmd_PlayVoice(void *self, s32 *args) {
    Voice_Queue(D_80058E1C[args[0]]);
    return 1;
}
