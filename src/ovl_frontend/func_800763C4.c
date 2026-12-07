/** Frontend_RunScreens @ 0x800763C4 (FRONTEND.OVL) [confirmed]
 * State machine loop: Frontend_GetScreen(ctx), then per frame calls handler+0xC(ctx,scr,1) while ctx+0x14!=0,
 * then handler(...,2); exits when ctx+0x1C == -1
 */
#include "common.h"

typedef struct Screen {
    s32 pad0[3];
    void (*onEvent)(void *, void *, s32);
} Screen;

typedef struct Frontend {
    s32 pad0[5];
    volatile s32 done;
    s32 pad18;
    s32 screenId;
    s32 pad20[5];
    s32 state[8];
} Frontend;

void Campaign_ApplyUnlocks();
void Campaign_RecordMissionResult(void *);
void Frontend_DrawWidgets(void *, void *);
Screen *Frontend_GetScreen(void *);
void Frontend_Init();
void Frontend_SelectStartScreen(void *);
void Frontend_Shutdown(void *);
void Frontend_UpdateWidgets(void *, void *);
void Gfx_BeginFrame();
void Gfx_EndFrame();
void Gfx_PresentEmptyFrame();
void Gfx_SetFrameInterval(s32);
void Gfx_WaitIdle();
void Obj_RenderAll();
void Obj_UpdateAll();
void Snd_StopAll();
void Xa_FadeOut(s32);
extern s32 D_8005C374;
extern s16 D_80065FBE[];
extern char D_800AAA18;
extern s32 g_RandomSeed;

void Frontend_RunScreens(Frontend *fe) {
    Screen *screen;
    s32 *st;

    Frontend_Init();
    Frontend_SelectStartScreen(fe);
    Gfx_SetFrameInterval(1);
    Campaign_ApplyUnlocks();
    st = &fe->state[0];
    Campaign_RecordMissionResult(&D_800AAA18);
    D_80065FBE[0] = 2;
    if (fe->screenId != -1) do {
        screen = Frontend_GetScreen(fe);
        fe->done = 0;
        while (fe->done == 0) {
            Gfx_BeginFrame();
            Obj_UpdateAll();
            Obj_RenderAll();
            st[6] = D_8005C374;
            screen->onEvent(fe, screen, 1);
            Frontend_UpdateWidgets(fe, screen);
            Frontend_DrawWidgets(fe, screen);
            Gfx_EndFrame();
            g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        }
        Gfx_WaitIdle();
        screen->onEvent(fe, screen, 2);
    } while (fe->screenId != -1);
    D_80065FBE[0] = 1;
    Frontend_Shutdown(fe);
    Xa_FadeOut(1);
    Snd_StopAll();
    Gfx_PresentEmptyFrame();
}
