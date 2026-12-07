/** Screen_DualVessel_Handler @ 0x80082230 (FRONTEND.OVL) [confirmed]
 * Handler of screen 25 (descriptor 0x80097D28): DualVessel_Open, DualVessel_HandleInput for pad 1 and 2 (input
 * >>16); when both confirm, DualVessel_Commit and ctx+0x1C = -1; Triangle -> 22; exit
 * Model_FreeAll/HiScores_LoadFromCard/Vram_Reset.
 */
#include "common.h"

void DualVessel_Open(void);
void Text_SetColor(s32);
void Mem_Free(void *);
void Model_FreeAll(void);
void Databank_Nop(void);
void HiScores_LoadFromCard(s32);
void Vram_Reset(void);
void Vram_AddPages(s32);
s32 DualVessel_UpdateBars(void *, void *);
void DualVessel_DrawModels(void *);
u32 Frontend_ReadMenuInput(void);
s32 DualVessel_HandleInput(void *, void *, u32, s32);
void DualVessel_Commit(void *, void *);
void Snd_Play(s32, s32);

typedef struct {
    u8 pad0[0x14];
    volatile s32 state;
    s32 pad18;
    s32 value;
    u8 pad20[8];
    s32 pages;
    s32 pad2c;
    s32 flag;
} ScreenCtx;

typedef struct {
    u8 pad0[4];
    void *models;
    u8 pad8[0xA];
    u8 busy;
    s8 result;
} ScreenData;

void Screen_DualVessel_Handler(ScreenCtx *ctx, ScreenData *data, s32 mode) {
    s8 result;
    u32 input;

    if (mode == 0) {
        DualVessel_Open();
        Text_SetColor(0x808080);
        return;
    }
    if (mode == 2) {
        Mem_Free(data->models);
        data->models = 0;
        Model_FreeAll();
        Databank_Nop();
        HiScores_LoadFromCard(1);
        Vram_Reset();
        Vram_AddPages(ctx->pages);
        return;
    }
    if (data->busy == 0 && DualVessel_UpdateBars(ctx, data) != 1) {
        result = data->result;
        if (result != -1) {
            DualVessel_DrawModels(data->models);
            ctx->value = data->result;
            ctx->state = 1;
            return;
        }
        input = Frontend_ReadMenuInput();
        if (ctx->flag == 0 || (input & 0x10001000)) {
            data->result = 0x16;
            Snd_Play(0xBB, 0xF);
        } else {
            s32 r;
            do { r = DualVessel_HandleInput(ctx, data, input, 0); } while (0);
            if (r != 0 || DualVessel_HandleInput(ctx, data, input >> 16, 1) != 0) {
            data->result = -1;
            ctx->value = result;
            ctx->state = 1;
            DualVessel_Commit(ctx, data);
            Snd_Play(0xD5, 0xF);
        }
        }
    }
    DualVessel_DrawModels(data->models);
}
