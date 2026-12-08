#include "common.h"
/** BorgTube_ActivateElement @ 0x800D1BF8 (GAME.OVL) [confirmed]
 * Dispatches by element type: 0x400 -> 800d1a88, 0x40/0x80/0x800 -> 800d1618, 0x8000 -> 80104ed4 with the string
 * 'PICKUP Weapon X', then takes one of the 15 active slots of the tube.
 */

struct BorgElement {
    s32 type;
    u8 pad4[0x44];
    s32 flags;
    u8 pad4C[0x10];
    s32 spinner;
};
struct BorgTube {
    u8 pad0[0x10];
    s32 count;
    struct BorgElement *slots[15];
};
extern void BorgTube_SpawnElementShip(struct BorgTube *, struct BorgElement *);
extern void BorgTube_SpawnElementHazard(struct BorgTube *, struct BorgElement *);
extern void BorgTube_SpawnPickup(struct BorgTube *, struct BorgElement *, s32 *);
extern void BorgTube_DisableSpinner(s32, struct BorgElement *);
extern s32 D_8006CC88;
void BorgTube_ActivateElement(struct BorgTube *tube, struct BorgElement *elem) {
    s32 i;
    for (i = 0; i < 15; i++) {
        if (tube->slots[i] == 0) {
    switch (elem->type) {
    case 0x800:
    case 0x40:
    case 0x80:
        BorgTube_SpawnElementShip(tube, elem);
        if (elem->type == 0x800 && (elem->flags & 0x40)) {
            BorgTube_DisableSpinner(elem->spinner, elem);
        }
        break;
    case 0x400:
        BorgTube_SpawnElementHazard(tube, elem);
        break;
    case 0x8000:
        BorgTube_SpawnPickup(tube, elem, &D_8006CC88);
        break;
    }
    tube->count++;
    tube->slots[i] = elem;
    return;
        }
    }
}
