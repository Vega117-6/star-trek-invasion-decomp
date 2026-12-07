/** bcmp @ 0x80043850 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */
#include "common.h"

s32 bcmp(u8 *s1, u8 *s2, s32 n) {
    while (*s1++ == *s2) {
        if (--n <= 0) {
            return 0;
        }
        s2++;
    }
    s1--;
    return *(volatile u8 *)s1 - *s2;
}
