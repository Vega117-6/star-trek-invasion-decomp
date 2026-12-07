/** Lib_SetIntr @ 0x8004895C (SLUS_009.24) [confirmed]
 * sets/clears the callback of an IRQ and updates I_MASK; ChangeClearPAD/RCnt for IRQ 0,4,5
 */
#include "common.h"

typedef struct IntrEnv { u16 interruptsInitialized; u16 inInterrupt; void *handlers[11]; u16 enabledInterruptsMask; u16 savedMask; } IntrEnv;
extern IntrEnv D_80050098;
extern volatile u16 *D_80051128;
extern void ChangeClearPAD(s32 val);
extern void ChangeClearRCnt(s32 t, s32 m);
#define G ((IntrEnv *)((u32)&D_80050098 >> 31 >> 1 | (u32)&D_80050098))
void *Lib_SetIntr(s32 irq, void *func) {
    void **h = (void **)((u32)D_80050098.handlers >> 31 >> 1 | (u32)D_80050098.handlers);
    IntrEnv *p;
    void *prev; s32 mask;
    prev = h[irq];
    if (func != prev && (p = (IntrEnv *)((u32)(h - 1) >> 31 >> 1 | (u32)(h - 1)), *(u16 *)((char *)h - 4) != 0)) {
        mask = *D_80051128 & 0xFFFF;
        *D_80051128 = 0;
        if (func != 0) {
            h[irq] = func;
            mask = mask | (1 << irq);
            p->enabledInterruptsMask |= 1 << irq;
        } else {
            h[irq] = 0;
            mask = mask & ~(1 << irq);
            *(u16 *)((char *)h + 0x2C) &= ~(1 << irq);
        }
        if (irq == 0) { ChangeClearPAD(func == 0); ChangeClearRCnt(3, func == 0); }
        if (irq == 4) ChangeClearRCnt(0, func == 0);
        if (irq == 5) ChangeClearRCnt(1, func == 0);
        if (irq == 6) ChangeClearRCnt(2, func == 0);
        *D_80051128 = mask;
    }
    return prev;
}
