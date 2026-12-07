/** ShieldBubble_Collapse @ 0x800DA3B8 (GAME.OVL) [confirmed]
 * For the ship's entry advances the timer (+8) to duration-20 if lower (duration = ushort g8011c308+0x288 * 30)
 * and plays event 0x7e 3 times; called from Ship_ApplyDamage 800bab88 when bolla[0x5E] drops below 0.
 */
#include "common.h"

typedef struct ShieldSlot {
    s32 owner;
    s32 unk04;
    s16 height;
    s16 unk0A;
} ShieldSlot;

extern u8 *D_8011E0E8;
extern u8 *D_8011C308;

s32 Snd_Play(s32, s32);

void ShieldBubble_Collapse(s32 owner) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (((ShieldSlot *)D_8011E0E8)[i].owner == owner) {
            s32 limit;
            s32 h = ((ShieldSlot *)D_8011E0E8)[i].height;
            limit = *(u16 *)(D_8011C308 + 0x288) * 30 - 0x14;
            if (h < limit) {
                ((ShieldSlot *)D_8011E0E8)[i].height = limit;
            }
            Snd_Play(0x7E, 0xF);
            Snd_Play(0x7E, 0xF);
            Snd_Play(0x7E, 0xF);
        }
    }
}
