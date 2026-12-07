/** Weapon_FindShipsInBlast @ 0x800AF078 (GAME.OVL) [confirmed]
 * Read: walks list 1 (link +0x130), keeps live ships with +0x3C>0, +0xFC&0x4002004, not hidden (0x10), filtered
 * by param_4 (0 all, 1 friendly +0xFC&0x4000==0, 2 hostile), distance <= param_2 (+12000 if +0xFC&0x100), writes
 * the pointers into param_3; called by Weapon_ApplyAreaDamage.
 */
#include "common.h"

typedef struct BlastObj {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[0x3C - 0xD];
    s32 health;
    u8 pad2[0xFC - 0x40];
    s32 flags;
    u8 pad3[0x130 - 0x100];
    struct BlastObj *next;
} BlastObj;

BlastObj *Obj_GetListHead(s32 listId);
s32 Weapon_GetBlastDistanceToShip(s32 source, BlastObj *ship);

/* Fills outShips with the ships within range; filterMode 0 = all, 1 = without 0x4000, 2 = with 0x4000 */
s32 Weapon_FindShipsInBlast(s32 source, s32 maxDistance, BlastObj **outShips, s32 filterMode) {
    BlastObj *ship;
    s32 count;
    s32 distance;
    s32 flags;

    count = 0;
    ship = Obj_GetListHead(1);
    if (ship != NULL) {
        do {
            if (ship->active != 0 && ship->health > 0) {
                flags = ship->flags;
                if ((flags & 0x04002004) && !(flags & 0x10) &&
                    (filterMode == 0 || (filterMode == 1 && !(flags & 0x4000)) ||
                     (filterMode == 2 && (flags & 0x4000)))) {
                    distance = Weapon_GetBlastDistanceToShip(source, ship);
                    if (ship->flags & 0x100) {
                        distance += 0x2EE0;
                    }
                    if (maxDistance >= distance) {
                        count++;
                        *outShips = ship;
                        outShips++;
                    }
                }
            }
            ship = ship->next;
        } while (ship != NULL);
    }
    return count;
}
