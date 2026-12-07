/** Carrier_LaunchFightersFromBays @ 0x80112090 (GAME.OVL) [confirmed]
 * Sole caller Carrier_Update (0x8011123c): calls Carrier_LaunchFighterFromBay for indices 0..3 with class record
 * (8011c2fc+short +200*0x44) and sums the launches.
 */
#include "common.h"

extern s32 Carrier_LaunchFighterFromBay(void *carrier, void *bay, s32 idx);
extern u8 *D_8011C2FC;

s32 Carrier_LaunchFightersFromBays(void **self)
{
    u8 *bay = D_8011C2FC + *(s16 *)((u8 *)self[0] + 0xC8) * 0x44;
    s32 n = 0;

    n += Carrier_LaunchFighterFromBay(self, bay, 0);
    n += Carrier_LaunchFighterFromBay(self, bay, 1);
    n += Carrier_LaunchFighterFromBay(self, bay, 2);
    n += Carrier_LaunchFighterFromBay(self, bay, 3);
    return n;
}
