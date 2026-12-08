#include "common.h"
/** Script_Op_MulAssign @ 0x8009DB74 (GAME.OVL) [confirmed]
 * Opcode 25: *lvalue *= top.
 */

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
s32 Script_Op_MulAssign(s32 arg0, s32 arg1, s32 arg2) {
    *D_8011D57C = *D_8011D57C * D_8011D558[-1];
    D_8011D558 -= 2;
    return arg2;
}
