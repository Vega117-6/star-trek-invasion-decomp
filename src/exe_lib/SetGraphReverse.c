/** SetGraphReverse @ 0x8001103C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { int (*f0)(); int (*f4)(); int (*f8)(); int (*fc)(); int (*ctl)(); int (*f14)(); int (*f18)(); int (*f1c)(); int (*f20)(); int (*f24)(); int (*getctl)(); } GPUFN_;
extern char D_80010138[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9C;
extern unsigned char D_80013F9E;
extern unsigned char D_80013F9F[];
int SetGraphReverse(int mode)
{
    unsigned char old = D_80013F9F[0];
    if (D_80013F9E >= 2) D_80013F98(D_80010138, mode);
    D_80013F9F[0] = mode;
    D_80013F94->ctl(D_80013F94->getctl(8) | (D_80013F9F[0] ? 0x08000080 : 0x08000000));
    if (D_80013F9C == 2) D_80013F94->ctl(D_80013F9F[0] ? 0x20000501 : 0x20000504);
    return old;
}
