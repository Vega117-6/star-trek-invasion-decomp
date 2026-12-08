#include "common.h"
/** DualBlastUnits_Close @ 0x8007FE88 (FRONTEND.OVL) [guessed]
 * RENAMED (see DualBlastUnits_Apply): exit animation of widgets 0x113-0x115 of screen 18.
 */

typedef struct DualSub {
    s32 unk0;
    s32 value4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s16 unk1C;
} DualSub;

typedef struct DualNode {
    s32 unk0;
    u16 flags;
    u8 pad6[0xA];
    DualSub *sub;
} DualNode;

typedef struct DualBlock {
    s32 unk0;
    u8 *base;
} DualBlock;

void DualBlastUnits_Close(DualBlock *arg0, u8 *arg1) {
    DualNode *node;
    DualSub *sub;

    node = *(DualNode **)(arg0->base + 0x114C);
    node->flags |= 1;
    sub = node->sub;
    sub->value4 = (s32) -sub->unk1C << 16;
    arg1[0x12]++;

    node = *(DualNode **)(arg0->base + 0x115C);
    node->flags |= 1;
    sub = node->sub;
    sub->value4 = (s32) -sub->unk1C << 16;
    arg1[0x12]++;

    node = *(DualNode **)(arg0->base + 0x113C);
    node->flags |= 1;
    sub = node->sub;
    sub->unk18 = 0xA;
    sub->value4 = 0;
    sub->unk10 = 0;
    arg1[0x12]++;
}
