#include "common.h"
/** Borg_GetShipTypeByFlag @ 0x80102C64 (GAME.OVL) [confirmed]
 * From the element type *param_1 (0x40 drone +0x5e4, 0x80/0x100/0x200 sphere +0x5f0, 0x800 tutu +0x5fc; assigned
 * in Borg_InitLevel via the names bgdrne/bgsphr/bgtutu) reads the ship and returns the entry of 0x44 bytes of
 * table 8011c2fc indexed by ship+0x1a (0 if absent); caller BorgTube_InitElementTransform.
 */

extern u8 *D_80117144;
extern u8 *D_8011C2FC;

s32 Borg_GetShipTypeByFlag(s32 *arg0) {
    u8 *ship;
    s32 flag;

    flag = *arg0;
    ship = 0;
    switch (flag) {
    case 0x40:
        ship = *(u8 **)(D_80117144 + 0x5E4);
        break;
    case 0x80:
    case 0x100:
    case 0x200:
        ship = *(u8 **)(D_80117144 + 0x5F0);
        break;
    case 0x800:
        ship = *(u8 **)(D_80117144 + 0x5FC);
        break;
    }
    if (ship != 0) {
        return (s32)(D_8011C2FC + ship[0x1A] * 0x44);
    }
    return 0;
}
