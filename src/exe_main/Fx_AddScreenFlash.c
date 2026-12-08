#include "common.h"
/** Fx_AddScreenFlash @ 0x800232E0 (SLUS_009.24) [confirmed]
 * adds r,g,b to the three flash counters in main RAM 0x80056998/0x8005699C/0x800569A0 (saturated at 0xFF; NOT
 * the scratchpad as the old note said); skipped when 0x80058DCA==2 (two players); 31 callers (Borg, weapons,
 * explosions, script, versus); decay in Fx_UpdateScreenFlash.
 */

s32 D_80056998;
s32 D_8005699C;
s32 D_800569A0;
extern s16 D_80058DCA;

void Fx_AddScreenFlash(s32 arg0, s32 arg1, s32 arg2) {
    if (D_80058DCA != 2) {
        D_80056998 += arg0;
        D_8005699C += arg1;
        D_800569A0 += arg2;
        if (D_80056998 >= 0x100) {
            D_80056998 = 0xFF;
        }
        if (D_8005699C >= 0x100) {
            D_8005699C = 0xFF;
        }
        if (D_800569A0 >= 0x100) {
            D_800569A0 = 0xFF;
        }
    }
}
