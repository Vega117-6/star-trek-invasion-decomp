/** PadSelectMenu_Close @ 0x80083D00 (FRONTEND.OVL) [confirmed]
 * Read: closes the PadSelect screen (called only by Screen_PadSelect_Handler): three widgets (0x6EC, 0x6FC,
 * 0x6DC) with exit animation and counter +0x12 incremented.
 */
#include "common.h"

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

void PadSelectMenu_Close(DualBlock *arg0, u8 *arg1) {
    DualNode *node;
    DualSub *sub;

    node = *(DualNode **)(arg0->base + 0x6EC);
    node->flags |= 1;
    sub = node->sub;
    sub->value4 = (s32) -sub->unk1C << 16;
    arg1[0x12]++;

    node = *(DualNode **)(arg0->base + 0x6FC);
    node->flags |= 1;
    sub = node->sub;
    sub->value4 = (s32) -sub->unk1C << 16;
    arg1[0x12]++;

    node = *(DualNode **)(arg0->base + 0x6DC);
    node->flags |= 1;
    sub = node->sub;
    sub->unk18 = 0xA;
    sub->value4 = 0;
    sub->unk10 = 0;
    arg1[0x12]++;
}
