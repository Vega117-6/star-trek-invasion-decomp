/** Lib_RestartIntr @ 0x80048B44 (SLUS_009.24) [confirmed]
 * Read: HookEntryInt(0x800500D0), restores the saved I_MASK and DPCR, ExitCriticalSection; libetc restartIntr.
 */
#include "common.h"

typedef struct IntrState { u16 active; u8 pad[0x30]; u16 mask; s32 control; u8 entry[1]; } IntrState;
extern IntrState D_80050098;
extern volatile u16 *D_80051128;
extern volatile s32 *D_8005112C;
extern s32 HookEntryInt(void *);
extern s32 ExitCriticalSection(void);

IntrState *Lib_RestartIntr(void) {
    IntrState *p = (IntrState *)((u32)&D_80050098 >> 31 >> 1 | (u32)&D_80050098);
    if (p->active != 0) return 0;
    HookEntryInt(p->entry);
    p->active = 1;
    *D_80051128 = p->mask;
    *D_8005112C = p->control;
    ExitCriticalSection();
    return p;
}
