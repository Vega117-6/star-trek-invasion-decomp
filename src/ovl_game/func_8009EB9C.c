/** Script_Op_InComposite @ 0x8009EB9C (GAME.OVL) [confirmed]
 * Opcode 69: Mission_IsInComposite(b, a, 0xff).
 */
#include "common.h"

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
u8 Mission_IsInComposite(s32, s32, s32);
s32 Script_Op_InComposite(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;
    u8 r;
    r = Mission_IsInComposite(D_8011D558[-1], D_8011D558[-2], 0xFF);
    sp = D_8011D558;
    sp[-2] = r;
    D_8011D558 = sp - 1;
    return arg2;
}
