/** Script_Op_InGroup @ 0x8009D9FC (GAME.OVL) [confirmed]
 * Opcode 20: replaces a,b with Mission_IsObjectInGroup(a, b).
 */
#include "common.h"

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
u8 Mission_IsObjectInGroup(s32, s32);
s32 Script_Op_InGroup(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;
    u8 r;
    r = Mission_IsObjectInGroup(D_8011D558[-2], D_8011D558[-1]);
    sp = D_8011D558;
    sp[-2] = r;
    D_8011D558 = sp - 1;
    return arg2;
}
