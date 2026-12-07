/** _sync @ 0x80013B5C (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern volatile unsigned long *D_80014070, *D_8001407C;
extern volatile int D_800140A0, D_800140A4;
extern int _exeque(void);
extern int set_alarm(void);
extern int get_alarm(void);
int _sync(int mode)
{
    int n;
    if (mode == 0) {
        set_alarm();
        while (D_800140A0 != D_800140A4) {
            _exeque();
            if (get_alarm()) return -1;
        }
        while ((*D_8001407C & 0x1000000) || !(*D_80014070 & 0x4000000)) {
            if (get_alarm()) return -1;
        }
        return 0;
    }
    n = (D_800140A0 - D_800140A4) & 0x3F;
    if (n) _exeque();
    if ((*D_8001407C & 0x1000000) || !(*D_80014070 & 0x4000000)) return n ? n : 1;
    return n;
}
