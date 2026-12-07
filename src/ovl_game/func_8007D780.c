/** Decoy_Update @ 0x8007D780 (GAME.OVL) [confirmed]
 * Installed in +0x48 by Weapon_DeployDecoy 8007D558 (disasm 8007D5B0): copies the owner's ext+0x2C (+0xD0) into
 * its own ext, Player_MoveShip, +0xB8 starts at 0x2EE (750) and decrements by 1, at 0x5A Ship_StartVanish, at
 * zero calls the destructor +0x4C.
 */
#include "common.h"

typedef struct Obj { u8 pad[0x2C]; s32 x2C; } Obj;
typedef struct Ref { Obj *obj; } Ref;
typedef struct Ship {
    Obj *obj;
    u8 pad04[0x48];
    void (*onDone)(struct Ship *);
    u8 pad50[0x68];
    s32 timer;
    u8 padBC[0x14];
    Ref *target;
} Ship;

extern s32 Player_MoveShip(Ship *, s32);
extern s32 Ship_StartVanish(Ship *);
extern Ref *D_80115ED4;

void Decoy_Update(Ship *ship) {
    Ref *target;

    target = ship->target;
    ship->obj->x2C = target->obj->x2C;
    if (target == D_80115ED4) Player_MoveShip(ship, 0); else Player_MoveShip(ship, 1);
    if (--ship->timer == 0x5A) {
        Ship_StartVanish(ship);
    }
    if (ship->timer <= 0) {
        ship->onDone(ship);
    }
}
