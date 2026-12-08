#include "common.h"
/** Lib_StopIntr @ 0x80048AA4 (SLUS_009.24) [confirmed]
 * Read: if 0x80050098 is active, saves I_MASK and DPCR, clears/masks them (DPCR & 0x77777777), ResetEntryInt;
 * libetc stopIntr, complement of Lib_StartIntr.
 */

typedef struct {
    u16 initialized;
    u16 inInterrupt;
    void *handlers[11];
    u16 enabledMask;
    u16 savedMask;
    s32 savedPcr;
} IntrEnv;
extern IntrEnv D_80050098;
extern volatile u16 *D_80051124;
extern volatile u16 *D_80051128;
extern volatile s32 *D_8005112C;
extern void EnterCriticalSection(void);
extern void ResetEntryInt(void);

void *Lib_StopIntr(void) {
    IntrEnv *env = (IntrEnv *)((u32)&D_80050098 >> 31 >> 1 | (u32)&D_80050098);
    if (env->initialized == 0) {
        return 0;
    }
    EnterCriticalSection();
    env->savedMask = *D_80051128;
    env->savedPcr = *D_8005112C;
    *D_80051124 = *D_80051128 = 0;
    *D_8005112C &= 0x77777777;
    ResetEntryInt();
    env->initialized = 0;
    return env;
}
