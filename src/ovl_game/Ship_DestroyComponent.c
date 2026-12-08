#include "common.h"
/** Ship_DestroyComponent @ 0x800BC0EC (GAME.OVL) [confirmed]
 * If ship alive: event 0x31 (Mission_PostShipEvent), part&=~2, Ship_StartComponentDestruction, recursion on the
 * linked part (char +0xf; parts +0x144 step 0x10, table 8005c9c4 step 0x3c); for player 8011e544 part 0 sets
 * +0x100|=2 and +0x104|=0x1000.
 */

typedef struct Comp {
    u32 flags;
    u8 pad0[0xF - 4];
    s8 parent;
} Comp;

typedef struct Ship {
    void *owner;
    u8 pad0[0xC - 4];
    s8 active;
    u8 pad1[0x100 - 0xD];
    u32 flags0;
    u32 flags1;
    u8 pad2[0x144 - 0x108];
    u8 *comps;
    u8 pad3[0x160 - 0x148];
    s16 type;
} Ship;

typedef struct ShipDef {
    u8 pad0[0x14];
    u8 *compDefs;
} ShipDef;

extern u8 D_8005C9B0[];
extern Ship *D_8011E544;
extern void Mission_PostShipEvent(s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Ship_StartComponentDestruction(Ship *ship, u8 *def, Comp *comp);

void Ship_DestroyComponent(Ship *ship, Comp *comp, u8 *def) {
    ShipDef *shipDef = (ShipDef *)(D_8005C9B0 + ship->type * 0x64);

    if (ship->active != 0) {
        s32 *owner = ship->owner;
        s32 parent;

        if (owner != 0) {
            Mission_PostShipEvent(owner[0x50 / 4], 0x31, owner[0x50 / 4], 1, 0);
        }
        comp->flags &= ~2;
        Ship_StartComponentDestruction(ship, def, comp);
        parent = comp->parent;
        if (parent != -1) {
            Ship_DestroyComponent(ship, (Comp *)(ship->comps + parent * 0x10), shipDef->compDefs + parent * 0x3C);
        }
        if (ship == D_8011E544 && (u8 *)comp == ship->comps) {
            ship->flags0 |= 2;
            ship->flags1 |= 0x1000;
        }
    }
}
