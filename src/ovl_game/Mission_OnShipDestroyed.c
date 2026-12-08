#include "common.h"
/** Mission_OnShipDestroyed @ 0x800AD280 (GAME.OVL) [confirmed]
 * (record, killer, force): if the ship is missing or alive and bit0 of +0x20 is free (or force!=0), sets the bit
 * and raises event 1 Destroyed (arguments killer, victim) with Script_RaiseEvent + Script_DispatchEvent to the
 * group. Callers: Ship_ApplyDamage, Script_DestroyShip, Player_Update, Ai_OrderApplyDamage, Ship_UpdateWarpOut.
 */

typedef struct {
    u8 pad0[0xC];
    s8 alive;
} ShipInfo;

typedef struct {
    s32 script;
    u8 pad4[0x18];
    ShipInfo *info;
    u8 flags;
} Mission;

s32 Script_RaiseEvent(s32, s32, s32, s32 *, s32);
s32 Script_DispatchEvent(Mission *, s32, s32, s32 *, s32);

void Mission_OnShipDestroyed(Mission *m, s32 ship, s32 force) {
    s32 args[2];

    if (m->info != 0 && m->info->alive == 0) {
        return;
    }
    if ((m->flags & 1) && force == 0) {
        return;
    }
    args[0] = ship;
    args[1] = (s32)m;
    Script_RaiseEvent(m->script, 0xFF, 1, args, 2);
    m->flags |= 1;
    Script_DispatchEvent(m, 1, 2, args, 0xFF);
}
