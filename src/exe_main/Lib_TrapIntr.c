/** Lib_TrapIntr @ 0x8004878C (SLUS_009.24) [confirmed]
 * strings 'unexpected interrupt(%04x)' and 'intr timeout': IRQ dispatcher
 */
#include "common.h"

typedef struct {
    u16 interruptsInitialized;
    u16 inInterrupt;
    void (*handlers[11])(void);
    u16 enabledInterruptsMask;
} IntrEnv;
extern IntrEnv D_80050098;
extern char D_80018FC8[];
extern char D_80018FE4[];
extern volatile u16 *D_80051124;
extern volatile u16 *D_80051128;
extern s32 D_80051130[];
extern s32 D_80051134[];
int printf(const char *, ...);
void ReturnFromException(void);
void Lib_TrapIntr(void)
{
    s32 i; s32 one;
    u16 mask;
    void (**h)(void);
    void (**hp)(void);
    IntrEnv *env = (IntrEnv *)((u32)&D_80050098 >> 31 >> 1 | (u32)&D_80050098);
    if (!env->interruptsInitialized) {
        printf(D_80018FC8, *D_80051124);
        ReturnFromException();
    }
    env->inInterrupt = 1;
    if ((mask = env->enabledInterruptsMask & *D_80051124 & *D_80051128)) {
        one = 1;
        h = env->handlers;
        do {
            for (i = 0; mask && i < 11; i++, mask >>= 1) {
                if (mask & 1) {
                    *D_80051124 = ~(one << i);
                    if (h[i]) h[i]();
                }
            }
        } while ((mask = D_80050098.enabledInterruptsMask & *D_80051124 & *D_80051128));
    }
    { u16 x = *D_80051124; u16 y = *D_80051128; mask = y & x; } if (mask) {
        s32 *p = D_80051130; s32 n = *p; s32 c; c = n; n++; *p = n;
        if (c > 0x800) {
            printf(D_80018FE4, *D_80051124, *D_80051128);
            D_80051134[-1] = 0;
            *D_80051124 = 0;
        }
    } else {
        D_80051130[0] = 0;
    }
    D_80050098.inInterrupt = 0;
    ReturnFromException();
}
