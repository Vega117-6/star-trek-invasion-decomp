/** Script_Op_Or @ 0x8009DD30 (GAME.OVL) [confirmed]
 * Opcode 32: logical or.
 */
#include "common.h"

extern s32 *D_8011D558;
extern u8 *D_8011D578;
s32 Script_Op_Or(s32 arg0, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    sp[-2] = sp[-2] || sp[-1];
    D_8011D558--;
    return arg2;
}
