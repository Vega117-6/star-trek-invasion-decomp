/** Script_Op_PushResult @ 0x8009E8E4 (GAME.OVL) [confirmed]
 * Opcode 76: pushes the last command result (thread+0x90).
 */
#include "common.h"

extern s32 *D_8011D558;
extern u8 *D_8011D578;
s32 Script_Op_PushResult(s32 arg0, s32 arg1, s32 arg2) {
    s32 v;
    v = *(s32 *)(D_8011D578 + 0x90);
    *D_8011D558++ = v;
    return arg2;
}
