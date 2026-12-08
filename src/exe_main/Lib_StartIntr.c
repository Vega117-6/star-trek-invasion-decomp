#include "common.h"
/** Lib_StartIntr @ 0x800486B4 (SLUS_009.24) [confirmed]
 * libetc startIntr: I_MASK=0, DPCR=0x33333333, setjmp + HookEntryInt, installs VSync and DMA
 */

typedef struct {
    u16 initialized;
    u16 inInterrupt;
    void *handlers[11];
    u16 enabledMask;
    u16 savedMask;
    s32 savedPcr;
    s32 buf[12];
    s32 stack[1024];
} IntrEnv;
typedef struct {
    s32 unk0;
    s32 dmacCallback;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 vsyncCallbacks;
} IntrCallbacks;
extern IntrEnv D_80050098;
extern IntrCallbacks *D_80051120;
extern volatile u16 *D_80051124;
extern volatile u16 *D_80051128;
extern volatile s32 *D_8005112C;
extern void Lib_IntrMemClear(void *, s32);
extern s32 setjmp(s32 *);
extern void Lib_TrapIntr(void);
extern void HookEntryInt(s32 *);
extern s32 Lib_StartIntrVSync(void);
extern s32 Lib_StartIntrDMA(void);
extern void _96_remove(void *);
extern void ExitCriticalSection(void);

void *Lib_StartIntr(void) {
    if (D_80050098.initialized != 0) {
        return 0;
    }
    *D_80051124 = *D_80051128 = 0;
    *D_8005112C = 0x33333333;
    Lib_IntrMemClear(&D_80050098, sizeof(IntrEnv) / 4);
    if (setjmp(D_80050098.buf) != 0) {
        Lib_TrapIntr();
    }
    D_80050098.buf[1] = (s32)&D_80050098.stack[1004];
    HookEntryInt(D_80050098.buf);
    D_80050098.initialized = 1;
    D_80051120->vsyncCallbacks = Lib_StartIntrVSync();
    D_80051120->dmacCallback = Lib_StartIntrDMA();
    _96_remove(D_80051120);
    ExitCriticalSection();
    return &D_80050098;
}
