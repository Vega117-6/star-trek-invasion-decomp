#include "common.h"
/** Script_Op_NotInGroup @ 0x8009DA54 (GAME.OVL) [confirmed]
 * Opcode 21: negation of Mission_IsObjectInGroup(a, b).
 */

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
u8 Mission_IsObjectInGroup(s32, s32);
s32 Script_Op_NotInGroup(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;
    u8 r;
    r = Mission_IsObjectInGroup(D_8011D558[-2], D_8011D558[-1]);
    sp = D_8011D558;
    sp[-2] = !r;
    D_8011D558 = sp - 1;
    return arg2;
}
