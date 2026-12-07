/** Snd_ServiceStarts @ 0x8003EE6C (SLUS_009.24) [confirmed]
 * Read: for active sounds with flag 2 and not 8 calls the callback +0x18; if flag 1 is set, frees with the
 * function from table 0x8004FA5C. Called from the vsync handler.
 */
#include "common.h"

typedef struct SndNode SndNode;
struct SndNode {
    u8 pad0[4];
    SndNode *next;
    u8 pad8[4];
    s16 kind;
    u16 flags;
    u8 pad10[8];
    void (*update)(SndNode *);
};
extern SndNode *D_800697F0;
extern SndNode *(*D_8004FA5C[])(SndNode *);

void Snd_ServiceStarts(void) {
    SndNode *n = D_800697F0;
    while (n != 0) {
        if ((n->flags & 0xA) == 2) {
            n->update(n);
        }
        if (n->flags & 1) {
            n = D_8004FA5C[n->kind](n);
        } else {
            n = n->next;
        }
    }
}
