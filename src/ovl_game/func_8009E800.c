/** Script_Op_PushLocal @ 0x8009E800 (GAME.OVL) [confirmed]
 * Opcode 48: pushes the thread's local variable +0x18 + index*4.
 */
#include "common.h"

extern s32 *D_8011D558;
extern u8 *D_8011D578;
s32 Script_Op_PushLocal(u8 **pc, s32 arg1, s32 arg2) {
    s32 v;
    v = ((s32 *)(D_8011D578 + 0x18))[*(*pc)++];
    *D_8011D558++ = v;
    return arg2;
}
