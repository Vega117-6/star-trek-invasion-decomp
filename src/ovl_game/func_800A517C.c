#include "common.h"
/** Script_Cmd_PlayVoiceUnlessControlScheme4 @ 0x800A517C (GAME.OVL) [confirmed]
 * 1 arg: if the control scheme 0x8005bd2c (0-2 digital, 3-5 analog, Pad_UpdateControlConfig 0x80071914) is not
 * 4, does Voice_Queue(0x80058e1c[arg]) as PlayVoice (cmd 23). 3 uses, always voice 102 (MISS1A, paired with
 * ShowControllerText).
 */

extern s16 D_8005BD2C;
extern u16 D_80058E1C[];
void Voice_Queue(s32 id);
s32 Script_Cmd_PlayVoiceUnlessControlScheme4(void *ctx, s32 *args) {
    s32 a = *args;
    if (D_8005BD2C != 4) {
        Voice_Queue(D_80058E1C[a]);
    }
    return 1;
}
