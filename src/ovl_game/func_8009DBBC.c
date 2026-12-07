/** Script_Op_DivAssign @ 0x8009DBBC (GAME.OVL) [confirmed]
 * Opcode 26: *lvalue /= top (divu).
 */
#include "common.h"

extern s32 *D_8011D558;
extern u32 *D_8011D57C;
s32 Script_Op_DivAssign(s32 arg0, s32 arg1, s32 arg2) {
    *D_8011D57C = *D_8011D57C / D_8011D558[-1];
    D_8011D558 -= 2;
    return arg2;
}
