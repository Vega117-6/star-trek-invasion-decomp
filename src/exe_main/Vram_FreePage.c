#include "common.h"
/** Vram_FreePage @ 0x8003CC74 (SLUS_009.24) [confirmed]
 * Until the free counter (byte +1 at 0x80069748+page*2) is exhausted, walks the list by width and does
 * Vram_UnlinkFree + Pool_Free on the nodes with +6 == page.
 */

typedef struct VramNode {
    s32 word0;
    s16 halfA4;
    s16 page;
    s32 word8;
    s16 halfC;
    s16 halfE;
    struct VramNode *next;
    s32 word14;
    s32 word18;
    s32 word1C;
} VramNode;

s32 Pool_Free(void *);
s32 Vram_UnlinkFree(void *);
VramNode *D_80056C10;
extern u8 D_80069749;

void Vram_FreePage(s32 arg0) {
    s32 more;
    VramNode *node;
    VramNode *next;

    more = *((u8 *)&D_80069749 + arg0 * 2);
    node = D_80056C10;
    if (more != 0) {
        do {
            next = node->next;
            if (node->page == arg0) {
                more = Vram_UnlinkFree(node);
                Pool_Free(node);
            }
            node = next;
        } while (more != 0);
    }
}
