/** Script_Op_PushObject16 @ 0x8009E5F4 (GAME.OVL) [confirmed]
 * Opcode 82: like opcode 44 with a big-endian u16 index.
 */
#include "common.h"

extern s32 *D_8011D558;
typedef struct { u8 pad[36]; } Obj36;
extern Obj36 *D_8011C2DC;
s32 Script_Op_PushObject16(u8 **pc, s32 arg1, s32 arg2) {
    u8 *p = *pc;
    s32 hi = p[0];
    s32 lo = p[1];
    s32 *sp;
    *pc = p + 2;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (s32)&D_8011C2DC[lo | (hi << 8)];
    return arg2;
}
