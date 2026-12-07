/** EnergyMenu_Apply @ 0x8007BCBC (FRONTEND.OVL) [confirmed]
 * Read: looks up the entry id in list 0x80093960 and writes (index-1) into option +5 (0x8005BD58); in GAME.OVL
 * Player_UpdateEnergy uses it for shield/weapon recharge.
 */
#include "common.h"

extern s16 Path_GetSegment[];
struct Menu { u8 pad[0x10]; u8 *data; };
struct Item { u8 pad[0x10]; s16 id; };
void EnergyMenu_Apply(struct Menu *menu, struct Item *item) {
    s16 i;
    s16 *tab = Path_GetSegment + 14;
    for (i = 1; item->id != tab[i]; i++) {
    }
    menu->data[5] = i - 1;
}
