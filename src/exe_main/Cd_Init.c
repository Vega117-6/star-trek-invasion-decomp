#include "common.h"
/** Cd_Init @ 0x80040358 (SLUS_009.24) [confirmed]
 * Read: Pool_Init, clears the table of 5 drivers and the flags 0x80056C3x..7x, then
 * CdInit/CdSyncCallback/CdReadyCallback/CdDataCallback(0)/VSyncCallback. Only caller: main.
 */

void *Pool_Init(void);
void CdInit(s32);
void CdSyncCallback(void *);
void CdReadyCallback(void *);
void CdDataCallback(void *);
s32 VSyncCallback(void *);
void EnterCriticalSection(void);
void ExitCriticalSection(void);
extern void func_80040418(void);
extern void func_80040578(void);

s32 D_80056C38;
s32 D_80056C3C;
s32 D_80056C40;
s32 D_80056C44;
s32 D_80056C48;
s32 D_80056C54;
s32 D_80056C5C;
s32 D_80056C60;
s32 D_80056C64;
s32 D_80056C68;
s32 D_80056C70;
s32 D_80056C74;
s32 D_80056C78;
extern s32 D_800699A0;

void Cd_Init(void) {
    s32 *p;
    s32 n;
    s32 count;

    Pool_Init();
    n = 0;
    count = 5;
    p = &D_800699A0;
    D_80056C40 = 0;
    D_80056C5C = 0;
    D_80056C74 = 0;
    D_80056C70 = 0;
    do {
        *p = 0;
        n += 1;
        p = (s32 *)((u8 *)p + 4);
    } while (n != count);
    D_80056C68 = 0;
    D_80056C60 = 0;
    D_80056C64 = 0;
    D_80056C54 = 0;
    D_80056C78 = 0;
    D_80056C48 = 0;
    D_80056C3C = 0;
    D_80056C38 = 0;
    CdInit(count);
    EnterCriticalSection();
    CdSyncCallback(&func_80040418);
    CdReadyCallback(&func_80040418);
    CdDataCallback(0);
    D_80056C44 = VSyncCallback(&func_80040578);
    ExitCriticalSection();
}
