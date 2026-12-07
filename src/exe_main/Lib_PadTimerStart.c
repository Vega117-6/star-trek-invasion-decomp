/** Lib_PadTimerStart @ 0x8004D820 (SLUS_009.24) [confirmed]
 * Read: saves the timeout and TMR_SYSCLOCK_VAL (system timer) in 0x8006C24C/0x8006C248.
 */
#include "common.h"

extern s32 D_8006C24C, D_8006C248;
void Lib_PadTimerStart(s32 t) {
    D_8006C24C = t;
    D_8006C248 = *(volatile u16 *)0x1F801120;
}
