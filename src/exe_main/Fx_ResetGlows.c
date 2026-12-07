/** Fx_ResetGlows @ 0x80026BF8 (SLUS_009.24) [confirmed]
 * zeroes the counter 0x8005BBB8 and the active flag (+0x1A) of the 10 slots of 0x3C bytes at 0x8005B960 (0x258
 * bytes, static, no Mem_Alloc); called from Game_Main.
 */
#include "common.h"

extern u8 D_8005B97A[];
extern s32 D_8005BBB8;
void Fx_ResetGlows(void) {
    s32 off;
    D_8005BBB8 = 0;
    for (off = 0x21C; off >= 0; off -= 0x3C) {
        *(s16 *)(D_8005B97A + off) = 0;
    }
}
