/** Script_Op_PushNone @ 0x8009E65C (GAME.OVL) [confirmed]
 * Opcode 72: pushes -1 (no object).
 */
#include "common.h"

extern s32 *D_8011D558;
s32 Script_Op_PushNone(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;

    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = -1;
    return arg2;
}
