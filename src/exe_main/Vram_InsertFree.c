#include "common.h"
/** Vram_InsertFree @ 0x8003CE44 (SLUS_009.24) [confirmed]
 * Increments the free counter and inserts the node sorted by width (+0xC, then +0xE) in the list from
 * 0x80056C10, and by height (+0xE, then +0xC) in the one from 0x80056C14.
 */

typedef struct VramNode {
    u8 pad0[6];
    s16 slot;
    u8 pad8[4];
    s16 x;
    s16 y;
    struct VramNode *nextX;
    struct VramNode *prevX;
    struct VramNode *nextY;
    struct VramNode *prevY;
} VramNode;

VramNode *D_80056C10;
VramNode *D_80056C14;
typedef struct { u8 v; u8 pad; } Cnt;
extern Cnt D_80069749[];

u8 Vram_InsertFree(VramNode *node) {
    VramNode *cur;
    VramNode *prev;
    s32 key;
    s32 val;

    D_80069749[node->slot].v++;
    cur = D_80056C10;
    while (cur->x < node->x) {
        cur = cur->nextX;
    }
    while (cur->x == node->x && cur->y < node->y) {
        cur = cur->nextX;
    }
    prev = cur->prevX;
    cur->prevX = node;
    node->nextX = cur;
    node->prevX = prev;
    if (prev != 0) {
        prev->nextX = node;
    } else {
        D_80056C10 = node;
    }

    cur = D_80056C14;
    while (cur->y < node->y) {
        cur = cur->nextY;
    }
    while (cur->y == node->y && cur->x < node->x) {
        cur = cur->nextY;
    }
    prev = cur->prevY;
    cur->prevY = node;
    node->nextY = cur;
    node->prevY = prev;
    if (prev != 0) {
        prev->nextY = node;
    } else {
        D_80056C14 = node;
    }
    return D_80069749[node->slot].v;
}
