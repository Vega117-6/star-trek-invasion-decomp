/** WeaponCharge_FindByShip @ 0x800D981C (GAME.OVL) [confirmed]
 * Read: returns the entry of 8011E0F0 (2 entries, stride 0x158) with ship +0 == param_1, or 0.
 */
#include "common.h"

typedef struct { s32 ship; u8 pad[0x154]; } Charge;
extern Charge *D_8011E0F0;
Charge *WeaponCharge_FindByShip(s32 ship) {
    Charge *c;
    s32 i;
    c = D_8011E0F0;
    for (i = 2; i > 0; i--) {
        if (c->ship == ship) {
            return c;
        }
        c++;
    }
    return NULL;
}
