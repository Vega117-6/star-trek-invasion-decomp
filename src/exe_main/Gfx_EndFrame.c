#include "common.h"
/** Gfx_EndFrame @ 0x80029CB4 (SLUS_009.24) [confirmed]
 * Gfx_CheckPrimBufferOverflow; if 0x80058DDA, adds Gfx_AddPauseOverlay, Movie_Draw, Gfx_SubmitFrame (0x8003D6B0)
 * with the OT, Gfx_WaitPending, Movie_FreeFinished; increments the frame counter 0x800569BC and if 0x80058E0C==0
 * sets 0x80058CA0=0x800569BC/0x1E; called from Game_Main, Game_PauseMenu, Frontend_RunScreens.
 */

void Gfx_CheckPrimBufferOverflow(void);
void Gfx_AddPauseOverlay(void);
s32 Gfx_SubmitFrame(s32 a, void *b, s32 c);
s32 Gfx_WaitPending(void);
void Movie_Draw(void *buf, u16 w, u16 h);
void Movie_FreeFinished(void);
void Movie_StartPending(void);
extern s32 D_800569C0;
extern s32 D_80058CA0;
extern s16 D_80058DDA;
extern u16 D_80058DFC;
extern u16 D_80058DFE;
extern s16 D_80058E0C;
extern s16 D_80059044;
extern u8 *D_8005C468[];
extern s32 D_8005C46C;
extern s32 D_8005C470;
extern s32 D_8005C478;
extern s16 D_8005C48C;
extern s32 g_FrameCounter;

void Gfx_EndFrame(void) {
    s32 orderTable;
    s32 frameIdx;

    Gfx_CheckPrimBufferOverflow();
    if (D_80058DDA != 0) {
        Gfx_AddPauseOverlay();
    }
    Movie_Draw(D_8005C468[0], D_80058DFC, D_80058DFE);
    frameIdx = D_8005C48C;
    orderTable = *(s32 *)(D_8005C468[0] + 0x70);
    D_8005C470 = Gfx_SubmitFrame(D_8005C46C, (s32)D_8005C468[0], *(s32 *)(orderTable + frameIdx * 4 - 4));
    if (D_80058E0C == 0) {
        Movie_StartPending();
    }
    D_8005C478 = Gfx_WaitPending();
    Movie_FreeFinished();
    g_FrameCounter += 1;
    if (D_80059044 == 0) {
        if (D_80058E0C == 0) {
            D_800569C0 += 1;
        }
    }
    if (D_80058E0C == 0) {
        D_80058CA0 = g_FrameCounter / 30;
    }
}
