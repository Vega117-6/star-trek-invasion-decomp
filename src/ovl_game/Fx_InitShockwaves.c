#include "common.h"
/** Fx_InitShockwaves @ 0x8010CED0 (GAME.OVL) [confirmed]
 * Sole caller Fx_InitAll: Mem_Alloc(0xB4) = 5 shockwaves of 0x24 bytes at 0x8012097C, zeroes life (short +0x12)
 * of each.
 */

extern void *Mem_Alloc(s32 size);
extern u8 *D_8012097C;
void Fx_InitShockwaves(void) {
    s16 i;
    u8 *base;
    D_8012097C = Mem_Alloc(0xB4);
    i = 0;
    base = D_8012097C;
    for (; i < 5; i++) {
        *(s16 *)(base + i * 0x24 + 0x12) = 0;
    }
}
