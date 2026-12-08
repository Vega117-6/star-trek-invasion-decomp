#include "common.h"
/** Screen_DualTimeLimit_Handler @ 0x8007F320 (FRONTEND.OVL) [confirmed]
 * Handler of screen 16 (descriptor 0x80097E50): DualTimeLimit_InitCursor/AnimateIn, Menu_CycleItem on
 * 0x80093C58, DualTimeLimit_Apply/Close, returns to 14.
 */

typedef struct DualTimeLimitCtx {
    s32 pad0[5];
    volatile s32 nextState;
    s32 pad1;
    s32 selected;
    s32 pad2[4];
    s32 hasMenu;
} DualTimeLimitCtx;

typedef struct DualTimeLimitItem {
    u8 pad0[0x10];
    s16 value;
    u8 done;
    s8 pending;
} DualTimeLimitItem;

extern void DualTimeLimit_InitCursor(void);
extern void DualTimeLimit_AnimateIn(DualTimeLimitCtx *ctx, DualTimeLimitItem *item);
extern void DualTimeLimit_Apply(DualTimeLimitCtx *ctx, DualTimeLimitItem *item);
extern void DualTimeLimit_Close(DualTimeLimitCtx *ctx, DualTimeLimitItem *item);
extern s32 Frontend_ReadMenuInput(void);
extern s16 Menu_CycleItem(void *list, s16 value, s32 step);
extern void Snd_Play(s32 sound, s32 volume);
extern u8 Fx_DrawAttachedGlowPair[];

void Screen_DualTimeLimit_Handler(DualTimeLimitCtx *ctx, DualTimeLimitItem *item, s32 mode) {
    s32 input;
    s32 step;
    void *list;

    if (mode == 0) {
        DualTimeLimit_InitCursor();
        DualTimeLimit_AnimateIn(ctx, item);
        return;
    }
    if (item->done != 0) {
        return;
    }
    if (item->pending != -1) {
        ctx->selected = item->pending;
        ctx->nextState = 1;
        return;
    }
    input = Frontend_ReadMenuInput();
    if (ctx->hasMenu == 0 || (input & 0x1000)) {
        DualTimeLimit_Close(ctx, item);
        item->pending = 0xE;
        Snd_Play(0xBB, 0xF);
        return;
    }
    if (input & 0x4000) {
        DualTimeLimit_Apply(ctx, item);
        DualTimeLimit_Close(ctx, item);
        item->pending = 0xE;
        Snd_Play(0xD5, 0xF);
        return;
    }
    if (input & 0x10) {
        list = Fx_DrawAttachedGlowPair + 0x9C;
        item->value = Menu_CycleItem(list, item->value, -1);
        Snd_Play(0xD5, 0xF);
    } else if (input & 0x40) {
        list = Fx_DrawAttachedGlowPair + 0x9C;
        item->value = Menu_CycleItem(list, item->value, 1);
        Snd_Play(0xD5, 0xF);
    }
}
