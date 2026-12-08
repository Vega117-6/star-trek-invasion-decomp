#include "common.h"
/** ShieldBubble_Start @ 0x800DA348 (GAME.OVL) [confirmed]
 * Picks a free entry or one already for the same ship among the 2 (the last one that matches), writes +0 ship,
 * +4 matrix pointer, +8 timer=0, +10 hit=0 and ship+0xfc |= 8; only caller Weapon_FireChargedPulsePhaser
 * 800fa8c4.
 */

extern u8 *D_8011E0E8;

void ShieldBubble_Start(void *arg0, s32 arg1) {
    u8 *found = NULL;
    s32 i;
    u8 *slot;

    for (i = 0; i < 2; i++) {
        slot = D_8011E0E8 + i * 0xC;
        if (*(void **)slot == NULL || *(void **)slot == arg0) {
            found = slot;
        }
    }
    if (found != NULL) {
        *(void **)found = arg0;
        *(s32 *)(found + 4) = arg1;
        *(s16 *)(found + 8) = 0;
        *(s16 *)(found + 0xA) = 0;
        *(s32 *)((u8 *)arg0 + 0xFC) = *(s32 *)((u8 *)arg0 + 0xFC) | 8;
    }
}
