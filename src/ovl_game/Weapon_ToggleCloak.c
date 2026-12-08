#include "common.h"
/** Weapon_ToggleCloak @ 0x8007D8A8 (GAME.OVL) [confirmed]
 * Fire handler of the slot 'CLOAKING DEVICE' (id 0x1B): if player state+0x130 is null calls Cloak_Start and
 * Mission_PostShipEvent(0x10), otherwise starts the closing with Fx_ReverseScaleEffect.
 */

struct CloakObj { u8 pad0[0x5C]; s32 state; };
struct ShipSlot { u8 pad[0x130]; u8 *cloak; };
struct ShipBase { u8 pad[0x50]; s32 id; };
struct Ship { struct ShipBase *base; };
void Mission_PostShipEvent2(s32 a, s32 b, s32 c, s32 d, s32 e);

extern struct Ship *D_80115ED4;
struct Slot { u8 pad[0x130]; u8 *cloak; u8 pad2[0x1C0 - 0x134]; };
extern struct Slot D_8005BDA8[];
extern s16 D_8011DAF6;
void Cloak_Start(struct Ship *ship, void *slot, s32 a, s32 b);
void Cloak_StartDecloak(void *slot);
void Mission_PostShipEvent(s32 a, s32 b, s32 c, s32 d, s32 e);

void Weapon_ToggleCloak(struct Ship *ship) {
    s32 idx = ship != D_80115ED4;
    struct Slot *slot = &D_8005BDA8[idx];
    u8 *cloak = slot->cloak;

    if (cloak == 0) {
        s32 id;
        Cloak_Start(ship, slot, 0, 0);
        id = ship->base->id;
        Mission_PostShipEvent(ship->base->id, 0x10, ship->base->id, 1, 1);
    } else {
        if (D_8011DAF6 != 0) {
            *(u16 *)(cloak + 0x88) += 0x276;
        }
        if (*(s32 *)(cloak + 0x5C) != 2) {
            Cloak_StartDecloak(slot);
        }
    }
}
