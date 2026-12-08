#include "common.h"
/** ShieldBubble_FlashHit @ 0x800DA478 (GAME.OVL) [confirmed]
 * Sets +10=1 (hit flag read by Draw) on the ship's entry only if the timer is below duration*30-20, i.e. outside
 * the final fade; called from Ship_ApplyDamage 800bab88 when ship+0xfc & 8 is set.
 */

typedef struct {
    s32 id;
    s32 pad4;
    s16 timer;
    s16 flash;
} ShieldSlot;

extern u8 *D_8011C308;
extern ShieldSlot *D_8011E0E8;

void ShieldBubble_FlashHit(s32 id) {
    s32 i;
    s16 one;
    u8 *base;
    ShieldSlot *p;

    i = 0;
    base = D_8011C308;
    one = 1;
    p = D_8011E0E8;
loop:
    if (p->id == id && *(u16 *)(base + 0x288) * 30 - 20 > p->timer) {
        p->flash = one;
    }
    i++;
    p++;
    if (i < 2) goto loop;
}
