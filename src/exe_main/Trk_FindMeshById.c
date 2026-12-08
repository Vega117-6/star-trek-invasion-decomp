#include "common.h"
/** Trk_FindMeshById @ 0x8002BBE8 (SLUS_009.24) [confirmed]
 * Scans the global mesh table 0x8005C4D8 (8-byte entries, count 0x800569E8) comparing the absolute value of
 * short +0xE with the parameter. Returns the entry or 0. Called from Trk_Parse.
 */

extern u8 D_8005C4D8[];
s32 D_800569E8;

void *Trk_FindMeshById(s32 arg0) {
    s32 offset;
    s32 limit;
    s32 id;
    u8 *entry;

    if (D_800569E8 > 0) {
        entry = D_8005C4D8;
        offset = 0;
        limit = D_800569E8 * 8;
        do {
            id = *(s16 *)(*(u8 **)(D_8005C4D8 + offset) + 0xE);
            if (id < 0) {
                id = -id;
            }
            if (arg0 == id) {
                return entry;
            }
            offset += 8;
            entry += 8;
        } while (offset < limit);
    }
    return NULL;
}
