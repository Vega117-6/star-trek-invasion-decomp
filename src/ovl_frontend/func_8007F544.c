#include "common.h"
/** DualTimeLimit_Close @ 0x8007F544 (FRONTEND.OVL) [confirmed]
 * Read: exit animation of the 4 entries (list 0x80093C5A) and widgets 0x123/0x124.
 */

typedef struct DualSub {
    s32 unk0;
    s32 value4;
    s32 unk8;
    s32 unkC;
    s32 value10;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
    s16 unk1E;
} DualSub;

typedef struct DualNode {
    s32 unk0;
    u16 flags;
    u8 pad6[0xA];
    DualSub *sub;
} DualNode;

typedef struct DualSlot {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    DualNode *node;
} DualSlot;

typedef struct DualBlock {
    s32 unk0;
    u8 *base;
} DualBlock;

extern s16 D_80093C60[];

void DualTimeLimit_Close(DualBlock *arg0, u8 *arg1) {
    s32 sum;
    s16 *idx;
    s32 i;
    DualNode *node;
    DualSub *sub;

    sum = 0;
    i = 4;
    idx = D_80093C60;
    do {
        node = ((DualSlot *)arg0->base + *idx)->node;
        node->flags |= 1;
        sub = node->sub;
        idx--;
        i--;
        sub->unk18 = sum;
        sum += 8;
        sub->value10 = (s32) -sub->unk1E << 16;
    } while (i != 0);

    node = *(DualNode **)(arg0->base + 0x124C);
    node->flags |= 1;
    sub = node->sub;
    sub->unk18 = sum;
    sub->value4 = 0;
    sub->value10 = 0;

    node = *(DualNode **)(arg0->base + 0x123C);
    node->flags |= 1;
    sub = node->sub;
    sum += 8;
    sub->unk18 = sum;
    sub->value4 = (s32) -sub->unk1C << 16;
    arg1[0x12] = 6;
}
