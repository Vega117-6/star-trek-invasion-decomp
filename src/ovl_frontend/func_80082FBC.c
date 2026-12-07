/** Screen_PadSelect_Handler @ 0x80082FBC (FRONTEND.OVL) [confirmed]
 * Handler of screen 11 (descriptor 0x800977B4): entries 0x6E/0x6F, X writes the chosen pad to 0x80093DA0 and
 * goes to 12, Triangle -> 2; PadSelectMenu_Close.
 */
#include "common.h"

typedef struct PadSelectCtx {
    s32 pad0[5];
    volatile s32 nextState;
    s32 pad1;
    s32 selected;
} PadSelectCtx;

typedef struct PadSelectItem {
    u8 pad0[0x10];
    s16 value;
    u8 done;
    s8 pending;
} PadSelectItem;

extern s32 D_80093DA0;

extern s32 Frontend_ReadMenuInput(void);
extern void PadSelectMenu_Close(PadSelectCtx *ctx, PadSelectItem *item);
extern void Snd_Play(s32 sound, s32 volume);

void Screen_PadSelect_Handler(PadSelectCtx *ctx, PadSelectItem *item, s32 mode) {
    s32 input;
    s32 flag;

    if (mode == 0) {
        flag = D_80093DA0 & 1;
        D_80093DA0 = flag;
        if (flag == 0) {
            item->value = 0x6F;
            return;
        }
        item->value = 0x6E;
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
    if (input & 0x10001000) {
        PadSelectMenu_Close(ctx, item);
        item->pending = 2;
        Snd_Play(0xBB, 0xF);
        return;
    }
    if (input & 0x40004000) {
        if (item->value == 0x6E) {
            D_80093DA0 = 0;
        } else {
            D_80093DA0 = 1;
        }
        PadSelectMenu_Close(ctx, item);
        item->pending = 0xC;
        Snd_Play(0xD5, 0xF);
        return;
    }
    if (input & 0x500050) {
        item->value = (s16)((u16)item->value ^ 1);
        Snd_Play(0xD5, 0xF);
    }
}
