#include "common.h"
/** Script_Op_PushConst16 @ 0x8009E4B0 (GAME.OVL) [confirmed]
 * Opcode 41: like opcode 40 with a big-endian u16 index.
 */

extern s32 *D_8011D558;
extern s32 *D_8011D554;

s32 Script_Op_PushConst16(u8 **pc, s32 unused, s32 ret) {
    s32 *sp;
    u8 *p;

    sp = D_8011D558;
    D_8011D558 = sp + 1;
    p = *pc;
    *sp = D_8011D554[(p[0] << 8) | p[1]];
    *pc += 2;
    return ret;
}
