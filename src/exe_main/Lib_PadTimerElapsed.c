#include "common.h"
/** Lib_PadTimerElapsed @ 0x8004D840 (SLUS_009.24) [confirmed]
 * Read: difference between TMR_SYSCLOCK_VAL and the saved instant (with modulo and division by 8 depending on
 * the mode) >= timeout.
 */

extern u32 D_8006C248;
extern u32 D_8006C24C;

s32 Lib_PadTimerElapsed(void) {
    u32 now;
    now = *(volatile u16 *)0x1F801120;
    if (now < D_8006C248) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            now += *(volatile u16 *)0x1F801128;
        } else {
            now += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return (now - D_8006C248) >= D_8006C24C;
    }
    return ((now - D_8006C248) >> 3) >= D_8006C24C;
}
