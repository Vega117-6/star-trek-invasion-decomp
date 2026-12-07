/** Script_Op_PushString @ 0x8009E514 (GAME.OVL) [confirmed]
 * Opcode 42 (opcode 43 at 0x8009e55c is an identical copy): pushes the pointer to the text after the length byte
 * and skips the string.
 */
#include "common.h"

extern s32 *D_8011D558;

s32 Script_Op_PushString(u8 **pc, void *self, s32 ret) {
    s32 *sp;

    sp = D_8011D558++;
    *sp = (s32)(*pc + 1);
    *pc += **pc;
    return ret;
}
