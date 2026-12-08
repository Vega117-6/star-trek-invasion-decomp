#include "common.h"
/** Script_Op_PushAttackPath @ 0x8009E6D4 (GAME.OVL) [confirmed]
 * Opcode 83 (push_path2): pushes the pointer to the section 15 record (attack path, 0x8011C278, step 0x44), not
 * a section 11 path; docs/modding.md sec. 6.
 */

extern s32 *D_8011D558;
extern u8 *D_8011D578;
typedef struct { u8 pad[68]; } RecPushAttackPath;
extern RecPushAttackPath *D_8011C278;
s32 Script_Op_PushAttackPath(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (s32)&D_8011C278[*(*pc)++];
    return arg2;
}
