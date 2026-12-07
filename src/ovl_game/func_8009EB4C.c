/** Script_Op_PushComposite @ 0x8009EB4C (GAME.OVL) [confirmed]
 * Opcode 68: pushes the reference to the composite at the byte index of table 0x8011c288 (step 0xC).
 */
#include "common.h"

extern s32 *D_8011D558;
extern u8 *D_8011D578;
typedef struct { u8 pad[12]; } RecPushComposite;
extern RecPushComposite *D_8011C288;
s32 Script_Op_PushComposite(u8 **pc, s32 arg1, s32 arg2) {
    s32 *sp;
    sp = D_8011D558;
    D_8011D558 = sp + 1;
    *sp = (s32)&D_8011C288[*(*pc)++];
    return arg2;
}
