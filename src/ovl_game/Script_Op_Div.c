#include "common.h"
/** Script_Op_Div @ 0x8009DCAC (GAME.OVL) [confirmed]
 * Opcode 30: a / b unsigned.
 */

extern s32 *D_8011D558;
s32 Script_Op_Div(s32 arg0, s32 arg1, s32 arg2) {
    u32 *sp;
    u32 t;
    sp = (u32 *)D_8011D558;
    t = sp[-2] / sp[-1];
    D_8011D558 = (s32 *)(sp - 1);
    sp[-2] = t;
    return arg2;
}
