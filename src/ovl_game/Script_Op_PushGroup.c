#include "common.h"
/** Script_Op_PushGroup @ 0x8009E774 (GAME.OVL) [confirmed]
 * Opcode 45: pushes the reference to the group at the byte index of table 0x8011c2e4 (step 0x14).
 */

extern s32 *D_8011D558;
extern u8 *D_8011D578;
typedef struct { u8 pad[20]; } RecPushGroup;
extern RecPushGroup *D_8011C2E4;
s32 Script_Op_PushGroup(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (s32)&D_8011C2E4[*(*pc)++];
    return arg2;
}
