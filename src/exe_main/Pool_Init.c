/** Pool_Init @ 0x8003C274 (SLUS_009.24) [confirmed]
 * Only once (guard 0x80056AA8): Mem_AllocTop(0x1900) = 200 nodes of 0x20, index 1..200 at +0 and free chain at
 * +4 (head 0x80056C08, tail 0x80056C00, counter 0x80056C04). Called from Cd_Init, Snd_Init and Vram_Init.
 */
#include "common.h"

void *Mem_AllocTop(s32);
void *D_80056AA8;
void *D_80056C00;
s32 D_80056C04;
void *D_80056C08;
typedef struct Node { s16 id; s16 pad; struct Node *next; u8 rest[0x18]; } Node;
void Pool_Init(void) {
    Node *cur;
    Node *next;
    s32 left;
    s16 id;
    if (D_80056AA8 == 0) {
        next = Mem_AllocTop(0x1900);
        D_80056AA8 = next;
        D_80056C08 = next;
        left = 0x1900;
        cur = next;
        id = 1;
        do {
            next++;
            left -= 0x20;
            cur->id = id++;
            cur->pad = 0;
            cur->next = next;
            cur = next;
        } while (left >= 0x40);
        cur->id = id;
        cur->pad = 0;
        cur->next = 0;
        D_80056C00 = cur;
        D_80056C04 = 0;
    }
}
