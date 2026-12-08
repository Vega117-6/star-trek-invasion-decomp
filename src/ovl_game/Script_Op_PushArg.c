#include "common.h"
/** Script_Op_PushArg @ 0x8009E910 (GAME.OVL) [confirmed]
 * Opcode 49: pushes the argument at the byte index of the current frame (thread+8).
 */

extern s32 *D_8011D558;
extern u8 *D_8011D578;
s32 Script_Op_PushArg(u8 **pc, s32 **frame, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (*frame)[*(*pc)++];
    return arg2;
}
