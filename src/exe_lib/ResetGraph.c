/** ResetGraph @ 0x80010EB8 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct { int (*f[13])(); int (*reset)(); } GPUFN_;
extern char D_80010104[], D_80010124[];
extern int D_80013F54[];
extern GPUFN_ *D_80013F94;
extern int (*D_80013F98)();
extern unsigned char D_80013F9C[];
extern unsigned char D_80013F9D[], D_80013F9E;
extern short D_80013FA0[], D_80013FA2[];
extern int D_8001401C[], D_80014030[];
extern void *memset(void *, int, int);
extern int printf(const char *, ...);
extern int ResetCallback(void);
extern void GPU_cw(unsigned long);
extern int _reset(int);
int ResetGraph(int mode)
{
    switch (mode & 7) {
    case 0:
    case 3:
        printf(D_80010104, D_80013F54, D_80013F9C);
    case 5:
        memset(D_80013F9C, 0, 0x80);
        ResetCallback();
        GPU_cw((unsigned long)D_80013F94 & 0xFFFFFF);
        D_80013F9C[0] = _reset(mode);
        D_80013F9D[0] = 1;
        D_80013FA0[0] = D_8001401C[D_80013F9C[0]];
        D_80013FA2[0] = D_80014030[D_80013F9C[0]];
        memset(D_80013F9C + 0x10, -1, 0x5C);
        memset(D_80013F9C + 0x6C, -1, 0x14);
        return D_80013F9C[0];
    }
    if (D_80013F9E >= 2) D_80013F98(D_80010124, mode);
    return D_80013F94->reset(1);
}
