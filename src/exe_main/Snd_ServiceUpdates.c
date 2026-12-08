#include "common.h"
/** Snd_ServiceUpdates @ 0x8003EF24 (SLUS_009.24) [confirmed]
 * Read: for sounds with flags 0x3FC calls the callback +0x18 and clears the flags. Called from the vsync ticks.
 */

typedef struct SndNode SndNode;

struct SndNode {
    s32 pad0;
    SndNode *next;
    s32 pad8;
    s16 type;
    u16 flags;
    s32 pad10;
    s32 pad14;
    void (*onTick)(SndNode *);
};

extern SndNode *D_800697F0;
extern SndNode *(*D_8004FA5C[])(SndNode *);

void Snd_ServiceUpdates(void) {
    SndNode *node;

    node = D_800697F0;
    if (node == NULL) {
        return;
    }
    do {
        if (node->flags & 0x3FC) {
            node->onTick(node);
            node->flags &= 0xFC17;
        }
        if (node->flags & 1) {
            node = D_8004FA5C[node->type](node);
        } else {
            node = node->next;
        }
    } while (node != NULL);
}
