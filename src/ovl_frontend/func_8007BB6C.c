#include "common.h"
/** Screen_Energy_Handler @ 0x8007BB6C (FRONTEND.OVL) [confirmed]
 * Handler of screen 7 (descriptor 0x80097AA8): entry from table 0x80093962[options+5], Menu_CycleItem on
 * 0x80093960, EnergyMenu_Apply/Close, returns to 2.
 */

typedef struct EnergyCfg {
    u8 pad0[5];
    s8 index;
} EnergyCfg;

typedef struct EnergyCtx {
    s32 pad0[4];
    EnergyCfg *cfg;
    volatile s32 nextState;
    s32 pad1;
    s32 selected;
} EnergyCtx;

typedef struct EnergyItem {
    u8 pad0[0x10];
    s16 value;
    u8 done;
    s8 pending;
} EnergyItem;

extern void EnergyMenu_Apply(EnergyCtx *ctx, EnergyItem *item);
extern void EnergyMenu_Close(EnergyCtx *ctx, EnergyItem *item);
extern s32 Frontend_ReadMenuInput(void);
extern u16 Menu_CycleItem(void *list, s16 value, s32 step);
extern void Snd_Play(s32 sound, s32 volume);
extern u16 D_80093962[];
extern u8 Path_GetSegment[];

void Screen_Energy_Handler(EnergyCtx *ctx, EnergyItem *item, s32 mode) {
    s32 input;
    s32 step;
    void *list;

    if (mode == 0) {
        item->value = D_80093962[ctx->cfg->index];
    }
    if (mode == 1 && item->done == 0) {
        if (item->pending != -1) {
            ctx->selected = item->pending;
            ctx->nextState = 1;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (input & 0x1000) {
            EnergyMenu_Close(ctx, item);
            item->pending = 2;
            Snd_Play(0xBB, 0xF);
            return;
        }
        if (input & 0x4000) {
            EnergyMenu_Apply(ctx, item);
            EnergyMenu_Close(ctx, item);
            item->pending = 2;
            Snd_Play(0xD5, 0xF);
            return;
        }
        if (input & 0x10) {
            list = Path_GetSegment + 0x1C;
            item->value = Menu_CycleItem(list, item->value, -1);
            Snd_Play(0xD5, 0xF);
        } else if (input & 0x40) {
            list = Path_GetSegment + 0x1C;
            item->value = Menu_CycleItem(list, item->value, 1);
            Snd_Play(0xD5, 0xF);
        }
    }
}
