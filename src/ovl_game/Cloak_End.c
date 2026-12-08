#include "common.h"
/** Cloak_End @ 0x8007DEC4 (GAME.OVL) [confirmed]
 * Verified: clears +0x130 of the player state, Mission_PostShipEvent(id,0x11,id,1,1) with id = *(*(+0x58 of
 * object)) +0x50, then destructor +0x4C; installed by Cloak_Start in +0x50, called by Cloak_Update at the end of
 * state 2
 */

typedef struct { u8 pad[0x50]; s32 id; } ShipInfo;
typedef struct { ShipInfo *info; } ShipRef;
typedef struct { u8 pad[0x130]; s32 cloaked; } CloakState;
typedef struct Obj {
    u8 pad[0x4C];
    void (*onEnd)(struct Obj *);
    u8 pad2[4];
    CloakState *cloak;
    ShipRef *ship;
} Obj;
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
void Cloak_End(Obj *o) {
    ShipInfo *info;
    o->cloak->cloaked = 0;
    info = o->ship->info;
    Mission_PostShipEvent(info->id, 0x11, info->id, 1, 1);
    o->onEnd(o);
}
