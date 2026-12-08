#include "common.h"
/** DualArenaMenu_Apply @ 0x80081E44 (FRONTEND.OVL) [confirmed]
 * Read: index of the entry in list 0x80093CAA -> option +0x30 (0x8005BD4C); 4 = random (read by
 * DualVessel_Commit, which picks arena 0xFC..0xFF).
 */

extern s16 Fx_DrawAttachedGlowPair[];

void DualArenaMenu_Apply(void *arg0, void *arg1) {
    s16 *p;
    s16 key;

    p = &Fx_DrawAttachedGlowPair[0x77];
    key = *(s16 *)((u8 *)arg1 + 0x10);
    while (*p != key) {
        p++;
    }
    *(s32 *)(*(u8 **)((u8 *)arg0 + 0x10) + 0x30) = p - &Fx_DrawAttachedGlowPair[0x77];
}
