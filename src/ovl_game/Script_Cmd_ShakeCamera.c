#include "common.h"
/** Script_Cmd_ShakeCamera @ 0x800A26F0 (GAME.OVL) [confirmed]
 * Cmd 44, 2 args: Cam_StartShake(a0 intensity 0..4, a1*3 frames); the shake is ignored if 0x8011c36c!=0. a1 in
 * tenths of a second. 39 uses in 9 DSMs.
 */

void Cam_StartShake(s32, s32);
s32 Script_Cmd_ShakeCamera(void *self, s32 *args) {
    s32 a;
    a = *args;
    args++;
    Cam_StartShake(a, *args * 3);
    return 1;
}
