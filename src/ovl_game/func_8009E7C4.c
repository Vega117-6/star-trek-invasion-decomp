#include "common.h"
/** Script_Op_PushByte @ 0x8009E7C4 (GAME.OVL) [confirmed]
 * Opcode 46 (opcode 50 at 0x8009e95c is an identical copy): pushes the immediate byte.
 */

extern s32 *D_8011D558;

s32 Script_Op_PushByte(u8 **pc, void *self, s32 ret) {
    s32 *sp;

    sp = D_8011D558++;
    *sp = *(*pc)++;
    return ret;
}
