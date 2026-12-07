/** Script_Op_PushArgRef @ 0x8009EAF8 (GAME.OVL) [confirmed]
 * Opcode 65: like opcode 49 but saves the address of the argument in 0x8011d57c.
 */
#include "common.h"

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
s32 Script_Op_PushArgRef(u8 **pc, s32 **frame, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    D_8011D57C = &(*frame)[*(*pc)++];
    *sp = *D_8011D57C;
    return arg2;
}
