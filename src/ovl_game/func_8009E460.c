/** Script_Op_PushConst8 @ 0x8009E460 (GAME.OVL) [confirmed]
 * Opcode 40: pushes the constant at the byte index of the constant block 0x8011d554.
 */
#include "common.h"

extern s32 *D_8011D558;
extern u8 *D_8011D578;
extern s32 *D_8011D554;
s32 Script_Op_PushConst8(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = D_8011D554[*(*pc)++];
    return arg2;
}
