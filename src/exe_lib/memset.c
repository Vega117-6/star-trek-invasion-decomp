/** memset @ 0x80013F20 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

void memset(unsigned char *s, unsigned char c, int n)
{
    char pad[4];
    int i = n - 1;
    if (n != 0) {
        do { *s = c; i--; s++; } while (i != -1);
    }
}
