/** _addque2 @ 0x80013434 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

typedef struct {
    void (*func)(unsigned long *, int);
    unsigned long *param;
    int mode;
    unsigned long data[21];
} QueueEntry;
extern unsigned char D_80013F9D;
extern int D_80013FA4, D_80013FA8;
extern volatile unsigned long *D_80014070, *D_8001407C;
extern volatile unsigned long D_80014090[];
extern unsigned long D_80014094[], D_80014098[];
extern volatile int D_800140A0, D_800140A4;
extern int D_800140A8;
extern volatile QueueEntry D_80014208[];
extern int set_alarm(void);
extern int get_alarm(void);
extern int _exeque(void);
extern int SetIntrMask(int);
extern int DMACallback(int, int (*)(void));
int _addque2(void (*func)(unsigned long *, int), unsigned long *param, int size, int mode)
{
    int i;
    unsigned long *p;
    set_alarm();
    while (((D_800140A0 + 1) & 0x3F) == D_800140A4) {
        if (get_alarm()) return -1;
        _exeque();
    }
    D_800140A8 = SetIntrMask(0);
    D_80013FA4 = 1;
    if (D_80013F9D == 0 || (D_800140A0 == D_800140A4 && !(*D_8001407C & 0x1000000) && D_80013FA8 == 0)) {
        while (!(*D_80014070 & 0x4000000));
        func(param, mode);
        D_80014090[0] = (unsigned long)func;
        D_80014094[0] = (unsigned long)param;
        D_80014098[0] = mode;
        SetIntrMask(D_800140A8);
        return 0;
    }
    DMACallback(2, _exeque);
    i = 0;
    if (size) {
        for (; i < size / 4; i++) D_80014208[D_800140A0].data[i] = param[i];
        D_80014208[D_800140A0].param = (unsigned long *)D_80014208[D_800140A0].data;
    } else {
        D_80014208[D_800140A0].param = param;
    }
    D_80014208[D_800140A0].mode = mode;
    D_80014208[D_800140A0].func = func;
    D_800140A0 = (D_800140A0 + 1) & 0x3F;
    SetIntrMask(D_800140A8);
    _exeque();
    return (D_800140A0 - D_800140A4) & 0x3F;
}
