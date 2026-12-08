#include "common.h"
/** Mission_ResolveNodes @ 0x80095B54 (GAME.OVL) [confirmed]
 * Called by Mission_ResolveReferences: for each node of 8011c29c (step 8, count 8011c292) stores in 80116134[i]
 * the record found by Mission_FindNodeRecord (object/group/composite).
 */

extern void *Mission_FindNodeRecord(void *node);

typedef struct Node {
    u8 unk0[8];
} Node;

extern Node *D_8011C29C;
extern u16 D_8011C292;
extern void **D_80116134;

void Mission_ResolveNodes(void) {
    Node *node = D_8011C29C;
    u16 i;

    for (i = 0; i < D_8011C292; i++, node++) {
        D_80116134[i] = Mission_FindNodeRecord(node);
    }
}
