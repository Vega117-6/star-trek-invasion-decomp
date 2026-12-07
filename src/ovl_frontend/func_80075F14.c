/** Frontend_Main @ 0x80075F14 (FRONTEND.OVL) [confirmed]
 * Partly read: InitMathTables, Cd_CancelAll, Frontend_UpdatePads, Snd_LoadBank(0x135) (frontend SGD bank) with
 * wait, buffer 0x36000, double DRAWENV buffer, HiScores_LoadFromCard, Frontend_RunScreens, Movie_Play,
 * Snd_UnloadBank; entry point of FRONTEND.OVL (state 0 of main).
 */
#include "common.h"

typedef struct MovieEntry {
    s32 id;
    s32 a;
    s32 b;
    s32 pad;
} MovieEntry;

extern MovieEntry D_80093840[];
extern s32 D_80093830[];
extern s32 D_8009383C;
extern s32 D_80093930;
extern s32 D_80056BC0;
extern s32 D_8005BCFC;
extern s32 D_8005BD10;
extern s32 D_8005BD24[];
extern u16 D_8005BD50;
extern u16 D_8005BD52;
extern s16 D_8005C370;
extern s32 D_800ABF50;
extern s32 D_800AAA18[];
extern s32 D_800AAA70[];
extern u16 D_800AAA78;
extern u16 D_800AAA7A;
extern s8 D_800AAA82;

void Cd_CallIdleHook(void);
void Cd_CancelAll(void);
void Cd_CancelAllAndWait(void);
void Demo_SelectRecording(s32);
void DrawSync(s32);
void Frontend_InitMathTables(void);
void Frontend_RunScreens(void *);
void Frontend_SwapDrawEnv(void *);
void Frontend_UpdatePads(void *);
void Frontend_WaitPadsReady(void);
void Gfx_ClearAllVram(void);
void Gfx_ClearVram(s32, s32);
void Gfx_Init(s32, s32, s32);
void Gfx_SetFrameInterval(s32);
void Gfx_SetResolution(s32, s32);
void Gfx_SubmitFrame(void *, s32, s32);
void Gfx_WaitIdle(void);
void HiScores_LoadFromCard(s32);
s32 Mem_Alloc(s32);
void Mem_Free(s32);
s32 Movie_Play(s32 *);
void Obj_DestroyAll(void);
void Obj_InitPool(void);
void Pad_Read(void);
s32 Res_GetSector(s32);
s32 Res_Load(s32, s32, s32);
void SetDefDispEnv(void *, s32, s32, s32, s32);
void SetDispMask(s32);
void Snd_LoadBank(s32);
s32 Snd_PollBankLoad(void);
void Snd_UnloadBank(void);
void Tim_LoadToRect(s32, s32, s32, s32, s32);
s32 VSync(s32);

s32 Frontend_Main(void) {
    s32 i;
    MovieEntry *e;
    MovieEntry *end;
    s32 *mp;
    s32 t0, buf, h, delay, n;

    Frontend_InitMathTables();
    Cd_CancelAll();
    Frontend_UpdatePads(D_800AAA18);
    D_800ABF50 = -1;
    Cd_CancelAllAndWait();
    Snd_LoadBank(0x135);
    while (Snd_PollBankLoad() == 0) {
    }
    Cd_CallIdleHook();
    if (D_8005BD24[0] == 0) {
        i = 0;
        Cd_CancelAllAndWait();
        D_80093830[0] = Mem_Alloc(0x36000);
        e = D_80093840;
        end = e + 3;
        if (e != end) {
        delay = 300;
        do {
            mp = D_80093830 - 1;
            if (i < 2) {
                D_8009383C = delay;
            } else {
                D_8009383C = 0;
            }
            mp[0] = Res_GetSector(e->id);
            mp[3] = e->a;
            mp[-1] = e->b;
            if (Movie_Play(mp - 3) == 0) {
                break;
            }
            e++; i++;
        } while (e != end);
        }
        Mem_Free(D_80093830[0]);
        Cd_CallIdleHook();
        Gfx_ClearVram(1, 0);
        SetDispMask(0);
        buf = Res_Load(0x126, 0, 0);
        Tim_LoadToRect(buf, 0, 0, 0x280, 0x1E0);
        Mem_Free(buf);
        SetDefDispEnv(D_800AAA70, 0, 0, 0x280, 0x1E0);
        D_800AAA82 = 0;
        D_800AAA78 = D_8005BD50;
        D_800AAA7A = D_8005BD52;
        Gfx_SubmitFrame(D_800AAA70, 0, 0);
        Gfx_WaitIdle();
        SetDispMask(1);
        t0 = VSync(-1);
        while (VSync(-1) - t0 < 0x1E0) {
            if (D_80093930 == 0) {
                HiScores_LoadFromCard(1);
                Frontend_WaitPadsReady();
                D_80093930 = 1;
            }
            Pad_Read();
            if ((D_80056BC0 & 0x4000) && VSync(-1) - t0 >= 0x12D) {
                break;
            }
            VSync(0);
        }
        SetDispMask(0);
        DrawSync(0);
        Gfx_Init(0x200, 0xF0, 0xDC);
        VSync(0);
        Gfx_ClearAllVram();
        Gfx_ClearVram(1, 0);
        SetDispMask(1);
    }
    Frontend_SwapDrawEnv(D_800AAA18);
    SetDispMask(0);
    if (D_8005BD10 == 9) {
        Cd_CancelAllAndWait();
        h = 0x1E0;
        Gfx_SetResolution(0x200, 0xF0);
        Gfx_SetFrameInterval(2);
        SetDispMask(0);
        buf = Res_Load(0x126, 0, 0);
        Tim_LoadToRect(buf, 0, 0, 0x280, h);
        Mem_Free(buf);
        SetDefDispEnv(D_800AAA70, 0, 0, 0x280, h);
        D_800AAA82 = 0;
        D_800AAA78 = D_8005BD50;
        D_800AAA7A = D_8005BD52;
        Gfx_SubmitFrame(D_800AAA70, 0, 0);
        n = 0x1E0;
        Gfx_WaitIdle();
        SetDispMask(1);
        do {
            VSync(0);
            n--;
        } while (n != 0);
        SetDefDispEnv(D_800AAA70, 0, 0, 0x200, 0xF0);
        Gfx_SubmitFrame(D_800AAA70, 0, 0);
        Gfx_Init(0x200, 0xF0, D_8005C370);
        Gfx_ClearVram(1, 0);
        Cd_CallIdleHook();
    }
    Obj_InitPool();
    Frontend_RunScreens(D_800AAA18);
    Obj_DestroyAll();
    Cd_CancelAll();
    Frontend_SwapDrawEnv(D_800AAA18);
    D_8005BD24[0]++;
    if (D_8005BCFC != 0) {
        Demo_SelectRecording(D_8005BCFC);
    }
    Snd_UnloadBank();
    return 1;
}
