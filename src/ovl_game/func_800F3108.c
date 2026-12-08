#include "common.h"
/** Hud_FindShipInfo @ 0x800F3108 (GAME.OVL) [confirmed]
 * Scans table 80119488 of records of 5 pointers (20 bytes, first field = name, first entry VALKYRIE 1, ends at a
 * null name) with strcmp and returns the record with the given name, or 0; only caller Hud_SelectLayout
 * (2-player game).
 */

s32 strcmp(s32, s32);
extern s32 D_80119488[];

s32 *Hud_FindShipInfo(s32 arg0) {
    s32 *entry;
    s32 name;

    entry = D_80119488;
    if (entry[0] == 0) {
        return NULL;
    }
    name = arg0 + 7;
    do {
        if (strcmp(name, entry[0]) == 0) {
            return entry;
        }
        entry = (s32 *)((u8 *)entry + 0x14);
    } while (entry[0] != 0);
    return NULL;
}
