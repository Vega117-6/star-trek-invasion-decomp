#include "common.h"
/** get_alarm @ 0x80013CD8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

extern volatile unsigned long *D_80014070, *D_80014074, *D_8001407C, *D_8001408C;
extern volatile int D_800140A0, D_800140A4;
extern int D_800140B0, D_800140B4, D_800140B8;
extern int D_80014094, D_80014098; extern volatile int D_80014090[];
extern char D_800102B8[], D_800102EC[];
extern int SetIntrMask(int);
extern int VSync(int);
extern int printf(const char *, ...);
int get_alarm(void)
{
    if (D_800140B4 < VSync(-1) || D_800140B8++ > 0xF0000) {
        *D_80014070;
        printf(D_800102B8, (D_800140A0 - D_800140A4) & 0x3F, *D_80014070, *D_8001407C, *D_80014074);
        printf(D_800102EC, D_80014090[0], D_80014094, D_80014098);
        D_800140B0 = SetIntrMask(0);
        D_800140A0 = D_800140A4 = 0;
        *D_8001407C = 0x401;
        *D_8001408C |= 0x800;
        *D_80014070 = 0x2000000;
        *D_80014070 = 0x1000000;
        SetIntrMask(D_800140B0);
        return -1;
    }
    return 0;
}
