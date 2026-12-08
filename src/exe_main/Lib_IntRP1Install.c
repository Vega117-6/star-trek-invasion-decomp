#include "common.h"
/** Lib_IntRP1Install @ 0x80043BA4 (SLUS_009.24) [confirmed]
 * Read: EnterCriticalSection, SysDeqIntRP+SysEnqIntRP(1, 0x80069A90) with two handlers, ExitCriticalSection;
 * called by InitPAD and PAD_init.
 */

extern int EnterCriticalSection(void);
extern int ExitCriticalSection(void);
extern int SysDeqIntRP(int, void *);
extern int SysEnqIntRP(int, void *);
extern s32 D_80069A90;
extern void *D_80069A94[];
extern s32 D_80069A9C;
extern void func_80043C54(void);
extern void func_80043CBC(void);

s32 Lib_IntRP1Install(void) {
    void **p;
    EnterCriticalSection();
    p = (void **)((u32)D_80069A94 >> 31 >> 1 | (u32)D_80069A94);
    p[0] = func_80043C54;
    p[1] = func_80043CBC;
    D_80069A90 = 0;
    D_80069A9C = 0;
    SysDeqIntRP(1, p - 1);
    SysEnqIntRP(1, p - 1);
    ExitCriticalSection();
    return 1;
}
