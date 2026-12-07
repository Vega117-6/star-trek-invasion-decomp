/** SetGraphQueue @ 0x800111B4 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { char pad[0x34]; int (*f34)(); } GPUFN_;
extern char D_8001017C[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9E;
extern unsigned char D_80013F9D[];
extern int DMACallback(int, void *);
int SetGraphQueue(int prio)
{
    int old = D_80013F9D[0];
    if (D_80013F9E >= 2) D_80013F98(D_8001017C, prio);
    if (prio != D_80013F9D[0]) {
        D_80013F94->f34(1);
        D_80013F9D[0] = prio;
        DMACallback(2, 0);
    }
    return old;
}
