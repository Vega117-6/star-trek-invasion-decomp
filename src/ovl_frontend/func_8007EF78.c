/** Screen_ModelView_Handler @ 0x8007EF78 (FRONTEND.OVL) [hot]
 * Screen 10 (0x80097B7C). Fixed title CARDASSIAN FIGHTER from sprite 90. Loads 0x17 (VALK1A.TRK), rotates the
 * model every frame and frees it on exit. After opening via debug, observe the model drawing and the return to
 * Options with Triangle.
 */
#include "common.h"

void Model_ResetAll(void);
void Vram_SetClutArea(s32, s32, s32);
s32 Trk_LoadByIndex(s32, s32);
void Math_SetIdentityMatrix(void *);
void Light_SetDirection(s32, void *);
void Light_SetColor(s32, s32, s32, s32);
void SetBackColor(s32, s32, s32);
void ModelScreen_AnimateIn(void *, void *);
void Model_FreeAll(void);
void Cam_Update(void *);
void Math_RotateMatrixY(void *, void *, s32);
void Math_OrthonormalizeMatrix(void *);
void Model_DrawAt(s32, void *, void *, s32, s32, s32, s32);
s32 Frontend_ReadMenuInput(void);
void ModelScreen_Close(void *, void *);
void Snd_Play(s32, s32);

typedef struct {
    u8 pad0[0x14];
    volatile s32 state;
    s32 pad18;
    s32 value;
} ScreenCtx;

typedef struct {
    u8 pad0[0x12];
    u8 busy;
    s8 result;
} ScreenData;

extern s32 D_800569EC[];
extern s32 D_80059870[];
extern s32 D_8005B538[];
extern u8 D_80093C08[];
extern u8 D_80093C18[];

void Screen_ModelView_Handler(ScreenCtx *ctx, ScreenData *data, s32 mode) {
    s8 result;

    if (mode == 0) {
        Model_ResetAll();
        Vram_SetClutArea(0x3F0, 0x100, 1);
        D_800569EC[0] = Trk_LoadByIndex(0x17, 0);
        Math_SetIdentityMatrix(D_80059870);
        Light_SetDirection(0, D_80093C18);
        Light_SetColor(0, 0xFF, 0, 0);
        SetBackColor(0x60, 0x60, 0x60);
        ModelScreen_AnimateIn(ctx, data);
        return;
    }
    if (mode == 2) {
        Model_FreeAll();
        return;
    }
    if (data->busy == 0) {
        result = data->result;
        if (result != -1) {
            ctx->value = result;
            ctx->state = 1;
            return;
        }
        Cam_Update(D_8005B538);
        Math_RotateMatrixY(D_80059870, D_80059870, 10);
        Math_OrthonormalizeMatrix(D_80059870);
        Model_DrawAt(D_800569EC[0], D_80093C08, D_80059870, 0, 0, 0, 1);
        if (Frontend_ReadMenuInput() & 0x1000) {
            ModelScreen_Close(ctx, data);
            data->result = 2;
            Snd_Play(0xBB, 0xF);
        }
    }
}
