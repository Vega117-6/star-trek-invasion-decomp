/** Script_Op_PushGlobalVar @ 0x8009E408 (GAME.OVL) [confirmed]
 * Opcode 39: pushes the +4 value of the global variable at the byte index of table 0x8011c294 (step 0xC).
 */
#include "common.h"

extern s32 *D_8011D558;
extern s32 *D_8011D57C;
typedef struct { s32 a; s32 value; s32 c; } GlobalVar;
extern GlobalVar *D_8011C294;
s32 Script_Op_PushGlobalVar(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = D_8011C294[*(*pc)++].value;
    return arg2;
}
