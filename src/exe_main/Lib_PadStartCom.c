/** Lib_PadStartCom @ 0x8004B3FC (SLUS_009.24) [confirmed]
 * Read: SysDeqIntRP/SysEnqIntRP(2,0x8006BFA8), I_STAT/I_MASK, ChangeClearRCnt(3,0); only caller PadStartCom.
 */
#include "common.h"

s32 ChangeClearRCnt(s32, s32);
s32 EnterCriticalSection(void);
s32 ExitCriticalSection(void);
s32 SysDeqIntRP(s32, s32 *);
s32 SysEnqIntRP(s32, s32 *);
extern s32 (*D_8005638C)(s32);
extern s32 D_800563BC;
extern s32 D_800563C0;
typedef struct { s32 status; s32 control; } PadRegisters;
extern PadRegisters *D_800563E8;
extern s32 D_8006BFA8[];
extern s32 D_8006BFB8[];
void Lib_PadStartCom(void) {
    volatile s32 *regs;
    D_800563C0 = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, D_8006BFA8);
    SysEnqIntRP(2, D_8006BFA8);
    {
    s32 n = 3;
    regs = (s32 *)D_800563E8;
    regs[0] = -2;
    regs[1] |= 1;
    ChangeClearRCnt(n, 0);
    }
    ExitCriticalSection();
    D_8005638C(D_800563BC);
    D_8005638C(D_800563BC + 0xF0);
    {
        s32 *clear; clear = D_8006BFB8; clear = (s32 *)((u32)clear + ((u32)clear >> 31 >> 1 >> 1));
        clear[1] = 0;
        clear[0] = 0;
    }
    D_800563C0 = 1;
}
