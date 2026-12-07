/** _otc @ 0x80012B04 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

extern void set_alarm(void);
extern int get_alarm(void);
extern volatile unsigned long *D_80014080;
extern volatile unsigned long *D_80014084;
extern volatile unsigned long *D_80014088;
extern volatile unsigned long *D_8001408C;
int _otc(unsigned long *ot, int n)
{
    *D_8001408C |= 0x08000000;
    *D_80014088 = 0;
    *D_80014080 = (unsigned long)&ot[n - 1];
    *D_80014084 = n;
    *D_80014088 = 0x11000002;
    set_alarm();
    while (*D_80014088 & 0x01000000) {
        if (get_alarm())
            return -1;
    }
    return n;
}
