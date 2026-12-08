#include "common.h"
/** BorgTube_UpdateDoors @ 0x800D47C4 (GAME.OVL) [confirmed]
 * Scans the doors of tube+4 (step 0x38) up to flag 0x10 (terminator) and calls the callback at +0x34 of each;
 * caller Borg_DrawInterior
 */

typedef void (*BorgDoorUpdateFn)(void *);

void BorgTube_UpdateDoors(void *arg0) {
    u8 *door;
    BorgDoorUpdateFn update;

    door = *(u8 **)((u8 *)arg0 + 4);
    while (!(*(s32 *)door & 0x10)) {
        update = *(BorgDoorUpdateFn *)(door + 0x34);
        update(door);
        door += 0x38;
    }
}
