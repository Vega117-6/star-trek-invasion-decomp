#include "common.h"
/** _exeque @ 0x80013714 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

typedef struct {
    void (*func)(unsigned long *, int);
    unsigned long *param;
    int mode;
    unsigned long data[21];
} QueueEntry;
extern int D_80013FA4;
extern void (*D_80013FA8)(void);
extern volatile unsigned long *D_80014070, *D_8001407C;
extern unsigned long D_80014090[];
extern volatile unsigned long D_80014094, D_80014098;
extern volatile int D_800140A0, D_800140A4;
extern int D_800140AC;
extern volatile QueueEntry D_80014208[];
extern int SetIntrMask(int);
extern int DMACallback(int, void (*)(void));
int _exeque(void)
{
    unsigned long *cur;
    volatile int *flag;
    if (*D_8001407C & 0x1000000) return 1;
    D_800140AC = SetIntrMask(0);
    if (D_800140A0 != D_800140A4 && !(*D_8001407C & 0x1000000)) {
        cur = (unsigned long *)((u32)D_80014090 >> 31 >> 1 | (u32)D_80014090);
        do {
            if (((D_800140A4 + 1) & 0x3F) == D_800140A0 && D_80013FA8 == 0)
                DMACallback(2, 0);
            while (!(*D_80014070 & 0x4000000));
            D_80014208[D_800140A4].func(D_80014208[D_800140A4].param, D_80014208[D_800140A4].mode);
            cur[0] = (unsigned long)D_80014208[D_800140A4].func;
            D_80014094 = (unsigned long)D_80014208[D_800140A4].param;
            D_80014098 = D_80014208[D_800140A4].mode;
            D_800140A4 = (D_800140A4 + 1) & 0x3F;
        } while (D_800140A0 != D_800140A4 && !(*D_8001407C & 0x1000000));
    }
    SetIntrMask(D_800140AC);
    if (D_800140A0 == D_800140A4 && !(*D_8001407C & 0x1000000)) {
        flag = (volatile int *)((u32)&D_80013FA4 >> 31 >> 1 | (u32)&D_80013FA4);
        if (*flag) {
            void (*cb)(void) = D_80013FA8;
            if (cb) {
                *flag = 0;
                cb();
            }
        }
    }
    return (D_800140A0 - D_800140A4) & 0x3F;
}
