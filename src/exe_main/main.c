/** main @ 0x80019188 (SLUS_009.24) [confirmed]
 * called from start; hardware and subsystem init, then a state machine on the table 0x8004F0F8.
 */
#include "common.h"

void Sys_Nop(void);
void ResetCallback(void);
void InitGeom(void);
int VSync(int);
void SetDispMask(int);
void SetVideoMode(int);
void ResetGraph(int);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
void Pad_Init(void);
void Ovl_AlignHeapAfterOverlay(void);
void Gfx_InitFrameQueue(void);
void Mem_Init(void);
void Vram_Init(void);
void Cd_Init(void);
void Res_Init(void);
void Cd_RegisterDriver(s32);
void Xa_LoadBank(s32, s32);
void Snd_Init(void);
void Math_InitSinTable(void);
void Game_InitSettings(void);
void Game_InitGlobals(void);
void Gfx_Init(s32, s32, s32);
void Cd_CancelAllAndWait(void);
void Res_Load(s32, void *, s32);
void Cd_CallIdleHook(void);
void Gte_SetDefaultZsf3(void);

typedef struct {
    s32 arg;
    u32 (*entry)(void);
} OverlayEntry;

extern OverlayEntry D_8004F0F8[];
extern s32 D_80056AB0;
extern s32 D_80056ABC;
extern s32 D_80056AC0;
extern u8 D_8006C268[];
u32 D_80056AC8;

void main(void) {
    OverlayEntry *e;

    ResetCallback();
    InitGeom();
    VSync(0);
    SetDispMask(0);
    VSync(0);
    SetVideoMode(0);
    ResetGraph(0);
    VSync(0x20);
    EnterCriticalSection();
    Pad_Init();
    ExitCriticalSection();
    Ovl_AlignHeapAfterOverlay();
    Gfx_InitFrameQueue();
    Mem_Init();
    Vram_Init();
    Cd_Init();
    Res_Init();
    Cd_RegisterDriver(D_80056AB0);
    Cd_RegisterDriver(D_80056ABC);
    Cd_RegisterDriver(D_80056AC0);
    Xa_LoadBank(0x139, 0x13A);
    Xa_LoadBank(0x13B, 0x13C);
    Snd_Init();
    EnterCriticalSection();
    Math_InitSinTable();
    Game_InitSettings();
    Game_InitGlobals();
    Gfx_Init(0x200, 0xF0, 0xDC);
    ExitCriticalSection();
    D_80056AC8 = 0;
loop:
    {
        e = &D_8004F0F8[D_80056AC8];
        if ((u32)e->entry >= (u32)D_8006C268) {
            Cd_CancelAllAndWait();
            Res_Load(e->arg, D_8006C268, 0);
            Cd_CallIdleHook();
        }
        Gte_SetDefaultZsf3();
        D_80056AC8 = e->entry();
    }
    if (D_80056AC8 < 2) goto loop;
    while (1) {
    }
}
