#include "common.h"
/** Ship_OnPartDestroyed @ 0x800BC20C (GAME.OVL) [confirmed]
 * Called only by Ship_UpdateComponentDestruction at timer end: part&=~3, ship counter +0x169++, activates (|3)
 * the short part +0xc and turns off the char part +0xe; for ship type +0xc=='d' at 2 and 3 destroyed parts posts
 * event 0x2a.
 */

typedef struct Slot {
    u32 flags;
    u8 pad4[4];
    u16 value;
    u16 padA;
    s16 mode;
    u8 padE;
    u8 state;
} Slot;

typedef struct Part {
    u32 flags;
    u8 pad4[8];
    s16 slotA;
    s8 slotB;
} Part;

typedef struct ShipDef {
    u8 pad[0x1A];
    u8 type;
} ShipDef;

typedef struct Owner {
    u8 pad[0x50];
    ShipDef *def;
} Owner;

typedef struct Ship {
    Owner *owner;
    u8 pad4[8];
    s8 kind;
    u8 padD[0x137];
    Slot *slots;
    u8 pad148[0x21];
    u8 destroyed;
} Ship;

extern u8 *D_8011C2FC;
void Mission_PostShipEvent(void *a, s32 ev, s32 b, s32 c, s32 d);
void Ship_OnPartDestroyed(Ship *ship, Part *part) {
    Slot *s;
    part->flags &= ~2; part->flags &= ~1;
    ship->destroyed++;
    if (part->slotA != -1) {
        s = ship->slots + part->slotA;
        s->flags |= 3;
    }
    if (part->slotB != -1) {
        s = &ship->slots[part->slotB]; s->flags &= ~2; s->flags &= ~1;
    }
    if (ship->kind == 0x64) {
        if (ship->destroyed == 2) {
            ship->slots->flags |= 8;
            ship->slots->value = *(u16 *)(D_8011C2FC + ship->owner->def->type * 0x44 + 0x3C);
            ship->slots->mode = 4;
            ship->slots->state = 2;
            Mission_PostShipEvent(ship->owner->def, 0x2A, 0, 0, 0);
        }
        if (ship->destroyed == 3) {
            Mission_PostShipEvent(ship->owner->def, 0x2A, 0, 0, 0);
        }
    }
}
