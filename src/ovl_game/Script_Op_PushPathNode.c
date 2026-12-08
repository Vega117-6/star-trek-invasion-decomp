#include "common.h"
/** Script_Op_PushPathNode @ 0x8009E684 (GAME.OVL) [confirmed]
 * Opcode 73: pushes the reference to the node at the byte index of table 0x8011c250 (step 0x44).
 */

typedef struct { u8 pad[0x44]; } PathNode;

extern PathNode *D_8011C250;
extern s32 *D_8011D558;

s32 Script_Op_PushPathNode(u8 **pc, void *self, s32 ret) {
    s32 *sp;

    sp = D_8011D558++;
    *sp = (s32)&D_8011C250[*(*pc)++];
    return ret;
}
