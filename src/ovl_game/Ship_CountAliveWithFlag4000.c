#include "common.h"
/** Ship_CountAliveWithFlag4000 @ 0x800B62F0 (GAME.OVL) [confirmed]
 * Read: counts the ships in list 1 with +0xc !=0 and bit 0x4000 of +0xfc; no caller in the decompiled code.
 */

u8 *Obj_GetListHead(s32);
s32 Ship_CountAliveWithFlag4000(void) {
    s32 n;
    u8 *s;
    n = 0;
    for (s = Obj_GetListHead(1); s != NULL; s = *(u8 **)(s + 0x130)) {
        if (*(s8 *)(s + 0xC) != 0 && (*(s32 *)(s + 0xFC) & 0x4000)) {
            n++;
        }
    }
    return n;
}
