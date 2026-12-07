/** Ship_StartAppear @ 0x800A5F78 (GAME.OVL) [confirmed]
 * Read: closes 0x20000 effects with +0x54==0, creates effect +0x54=1 with +0x48=Ship_UpdateAppear (+0xb8 from
 * 0), clears flag 0x10, sets +0xfc|=0x400000; callers Ai_OrderSetCloak, Ai_OrderSuspendShip.
 */
#include "common.h"

typedef struct ShipObj {
    u8 pad0[0xC];
    s8 alive;
    u8 team;
    u8 pad0E[0x32];
    void *drawFn;
    u8 pad44[4];
    void *updateFn;
    void (*killFn)(struct ShipObj *);
    u8 pad50[4];
    s32 state;
    u8 pad58[0x60];
    s32 timer;
    u8 padBC[0x14];
    struct ShipObj *owner;
    s32 ownerAux;
    u8 padD8[0x24];
    u32 flags;
    u32 flags2;
    u8 pad104[0x2C];
    struct ShipObj *next;
    u8 pad134[0x10];
    u8 *parts;
    u8 pad148[0x18];
    s16 type;
    u16 subType;
    s16 aux;
} ShipObj;

typedef struct ShipDef {
    s16 partCount;
    u8 pad[0x62];
} ShipDef;

extern ShipDef D_8005C9C0[];
extern ShipObj *Obj_GetListHead(s32 list);
extern ShipObj *Obj_Create(s32 type, s32 a, s32 b, s32 c, s32 d);
extern void Ship_UpdateAppear(ShipObj *o);
extern void Ship_DrawCloakFade(ShipObj *o);

void Ship_StartAppear(ShipObj *ship) {
    ShipObj *o;
    s32 i;
    u32 mk;

    o = Obj_GetListHead(1);
    if (o != 0) {
        mk = 0x20000;
        for (; o != 0; o = o->next) {
            if (o->alive != 0 && (o->flags2 & mk) && o->state == 0 && o->owner == ship) {
                o->killFn(o);
            }
        }
    }
    for (o = Obj_GetListHead(1); o != 0; o = o->next) {
        if (o->alive != 0 && (o->flags2 & 0x20000) && o->state == 1 && o->owner == ship) {
            return;
        }
    }
    o = Obj_Create(ship->type, 0, 0, 0, 1);
    o->updateFn = Ship_UpdateAppear;
    o->timer = 0;
    o->owner = ship;
    o->ownerAux = ship->aux;
    o->drawFn = Ship_DrawCloakFade;
    o->type = ship->type;
    o->flags |= 3;
    o->flags2 |= 0x20000;
    o->subType = ship->subType;
    o->team = ship->team;
    o->state = 1;
    for (i = 0; i < D_8005C9C0[ship->type].partCount; i++) {
        *(s32 *)(o->parts + i * 16) = *(s32 *)(ship->parts + i * 16);
    }
    if (ship->flags & 0x10) {
        ship->flags ^= 0x10;
    }
    ship->flags |= 0x400000;
}
