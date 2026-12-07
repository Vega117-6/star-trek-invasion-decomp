/** BorgTube_LinkElement @ 0x800D10DC (GAME.OVL) [confirmed]
 * Appends param_3 to the tail of the list headed by node+0x18 (nodes at tube+0xc step 0x1c), next +0x6c prev
 * +0x70, node index in +0x58; callers CreateElements and UpdateElementNode.
 */
#include "common.h"

void BorgTube_LinkElement(void *arg0, s32 arg1, void *arg2) {
    u8 *base = *(u8 **)((u8 *)arg0 + 0xC);
    s32 offset = arg1 * 0x1C;
    u8 *elem;
    u8 *head;
    u8 *cur;

    *(s32 *)((u8 *)arg2 + 0x58) = arg1;
    elem = base + offset;
    head = *(u8 **)(elem + 0x18);
    if (head == NULL) {
        *(void **)(elem + 0x18) = arg2;
        *(s32 *)((u8 *)arg2 + 0x6C) = 0;
        *(void **)((u8 *)arg2 + 0x70) = NULL;
        return;
    }
    cur = head;
    if (*(u8 **)(cur + 0x6C) != NULL) {
        do {
            cur = *(u8 **)(cur + 0x6C);
        } while (*(u8 **)(cur + 0x6C) != NULL);
    }
    *(void **)(cur + 0x6C) = arg2;
    *(s32 *)((u8 *)arg2 + 0x6C) = 0;
    *(u8 **)((u8 *)arg2 + 0x70) = cur;
}
