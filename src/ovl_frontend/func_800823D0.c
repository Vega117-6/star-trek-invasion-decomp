/** DualVessel_HandleInput @ 0x800823D0 (FRONTEND.OVL) [confirmed]
 * Read: button 0x4000 (X) confirms the ship of player param_4 (sounds 0xCF/0xD0), returns 1 when both have
 * confirmed; 0xA0 (left/right) -> DualVessel_Cycle and sound 0xCE.
 */
#include "common.h"

extern void Snd_Play(s32 id, s32 vol);
extern void DualVessel_Cycle(void *a, void *b, s32 buttons, s32 idx);

s32 DualVessel_HandleInput(void *a0, s32 **a1, s32 buttons, s32 idx) {
    s32 *slots = a1[1];
    if (buttons & 0x4000) {
        switch (idx) {
        case 0:
            Snd_Play(0xCF, 0xF);
            break;
        case 1:
            Snd_Play(0xD0, 0xF);
            break;
        }
        if (slots[0] & slots[1]) {
            return 1;
        }
        slots[idx] = 1;
    } else if (buttons & 0xA0) {
        DualVessel_Cycle(a0, a1, buttons, idx);
        Snd_Play(0xCE, 0xF);
    }
    return 0;
}
