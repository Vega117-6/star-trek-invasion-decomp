/** NamedObj_SetupPMine @ 0x800C6A6C (GAME.OVL) [confirmed]
 * Handler for the name 'PMINE' in the object name table 0x80116f18: makes the object a mine
 * (Weapon_InitProjectileEntity with weapon 0x11) and removes the radar flags 0x8000/0x8000000/0x80000000.
 */
#include "common.h"

typedef struct { u8 pad[0xFC]; s32 flags; } ShipState;
typedef struct { u8 pad[0x1C]; ShipState *state; } NamedObj;
void Weapon_InitMineEntity(ShipState *a, ShipState *b, s32 c, s32 d, s32 e);
void NamedObj_SetupPMine(NamedObj *o) {
    ShipState *st = o->state;
    st->flags |= 0x2000;
    if (st->flags & 0x8000) {
        st->flags ^= 0x8000;
    }
    if (st->flags & 0x8000000) {
        st->flags ^= 0x8000000;
    }
    if (st->flags & 0x80000000) {
        st->flags ^= 0x80000000;
    }
    Weapon_InitMineEntity(o->state, o->state, 0, 0x11, 0);
}
