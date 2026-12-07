/** _reset @ 0x80013A00 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern volatile unsigned long *D_80014070, *D_8001407C, *D_8001408C;
extern volatile int D_800140A0, D_800140A4;
extern int D_800140B0;
extern unsigned char D_80014104[], D_80014208[];
extern int SetIntrMask(int);
extern int _version(int);
extern void *memset(void *, int, int);
int _reset(int mode)
{
    D_800140B0 = SetIntrMask(0);
    D_800140A0 = D_800140A4 = 0;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_8001407C = 0x401;
        *D_8001408C |= 0x800;
        *D_80014070 = 0;
        memset(D_80014104, 0, 0x100);
        memset(D_80014208, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_8001407C = 0x401;
        *D_8001408C |= 0x800;
        *D_80014070 = 0x2000000;
        *D_80014070 = 0x1000000;
        break;
    }
    SetIntrMask(D_800140B0);
    return (mode & 7) ? 0 : _version(mode);
}
