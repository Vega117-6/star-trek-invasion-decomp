#include "common.h"
/** _addque @ 0x80013410 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
 */

void _addque2(s32, s32, s32, s32);
void _addque(s32 arg0, s32 arg1, s32 arg2) {
    _addque2(arg0, arg1, 0, arg2);
}
