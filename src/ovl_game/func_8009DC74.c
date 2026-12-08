#include "common.h"
/** Script_Op_Mul @ 0x8009DC74 (GAME.OVL) [confirmed]
 * Opcode 29: a * b.
 */

extern s32 *D_8011D558;
s32 Script_Op_Mul(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;
    s32 t;
    sp = D_8011D558;
    t = sp[-2] * sp[-1];
    D_8011D558 = sp - 1;
    sp[-2] = t;
    return arg2;
}
