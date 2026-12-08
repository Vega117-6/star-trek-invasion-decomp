#include "common.h"
/** Script_Op_Return @ 0x8009E998 (GAME.OVL) [confirmed]
 * Opcodes 37 and 67: at depth 0 ends the script (0x8011d584 = 1), otherwise restores result (thread+0x90),
 * constants, frame, pc, pops the arguments and decrements thread+0x8d.
 */

extern s32 D_8011D554;
extern s32 *D_8011D558;
extern u8 *D_8011D578;
extern u8 D_8011D584;

s32 Script_Op_Return(s32 *arg0, s32 *arg1) {
    u8 *obj;
    u8 flag;
    s32 a;
    s32 b;
    s32 *sp;

    obj = D_8011D578;
    flag = obj[0x8D] == 0;
    D_8011D584 = flag;
    if (!(flag & 0xFF)) {
        a = *--D_8011D558; sp = --D_8011D558; *(s32 *)(obj + 0x90) = a; b = *sp; sp = --D_8011D558; D_8011D554 = b; *arg1 = *sp;
        *arg0 = *--D_8011D558;
        D_8011D558 -= *(u16 *)--D_8011D558;
        D_8011D578[0x8D]--;
    }
    return D_8011D584 == 0;
}
