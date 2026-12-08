#include "common.h"
/** Script_Op_PushObject8 @ 0x8009E5A4 (GAME.OVL) [confirmed]
 * Opcode 44: pushes the reference to the object at the byte index of table 0x8011c2dc (step 0x24).
 */

extern s32 *D_8011D558;
extern u8 *D_8011D578;
typedef struct { u8 pad[36]; } RecPushObject8;
extern RecPushObject8 *D_8011C2DC;
s32 Script_Op_PushObject8(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (s32)&D_8011C2DC[*(*pc)++];
    return arg2;
}
