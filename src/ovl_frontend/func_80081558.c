#include "common.h"
/** DualAiMenu_StepBack1 @ 0x80081558 (FRONTEND.OVL) [guessed]
 * RENAMED from StepAnimB: reverse step of DualAiMenu_StepForward1, called by the handler when the state drops to
 * 2.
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
    s16 unk1E;
    s32 unk20;
    s32 unk24;
} DualSub;

typedef struct DualNode {
    s32 unk0;
    u16 flags;
    u8 pad6[0xA];
    DualSub *sub;
    s32 unk14;
    struct DualNode *next18;
    s16 unk1C;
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

typedef struct DualAiEvent {
    u8 pad0[0x10];
    s16 key;
    u8 steps;
} DualAiEvent;

extern s16 D_80093C94[];

void DualAiMenu_StepBack1(DualBlock *arg0, DualAiEvent *arg1) {
    s16 *p;
    DualNode *node;
    DualNode *next;
    DualSub *sub;
    DualBlock *blk;
    s32 key;
    s32 k;

    p = D_80093C94;
    while (*p++ != arg1->key) {
    }
    node = ((DualSlot *)arg0->base + *p)->node;
    node->flags |= 1;
    node->next18->sub->value4 = node->next18->sub->unk0 + 0x200000;
    arg1->steps++;

    node = *(DualNode **)(arg0->base + 0x10DC);
    sub = node->sub;
    sub->value4 = (s32) node->unk1C << 16;
    arg1->steps++;
    sub->unk24 = 0x200000;
    arg1->steps++;
}
