#include "common.h"
/** Fx_AcquireSortGroup @ 0x80109C34 (GAME.OVL) [confirmed]
 * Scans the 29 slots of 0x80121180: if one has counter +2 != 0 and key +8 == param (object) increments +2 and
 * returns it; otherwise takes the LAST slot with +2 == 0 (the loop does not stop at the first free one), writes
 * key +8, +2 = 1, flag +0 = 0; NULL if none free. Callers: Fx_AttachDamageTrail, Fx_SpawnDebris,
 * Fx_SpawnExplosionAt, Fx_SpawnShipExplosion. The counter is never decremented: it is only zeroed when the timer
 * expires (Fx_UpdateSortGroups).
 */

extern void *D_80121180;

void *Fx_AcquireSortGroup(s32 arg0) {
    void *base;
    u8 *cur;
    u8 *free;
    s16 i;
    s16 used;

    base = D_80121180;
    free = NULL;
    i = 0;
    cur = base;
    do {
        used = *(s16 *)(cur + 2);
        if (used != 0) {
            if (*(s32 *)(cur + 8) == arg0) {
                *(s16 *)(cur + 2) = used + 1;
                return base;
            }
        } else {
            free = cur;
        }
        i += 1;
        cur += 0x10;
        base = (u8 *)base + 0x10;
    } while (i < 0x1D);
    if (free == NULL) {
        return NULL;
    }
    *(s32 *)(free + 8) = arg0;
    *(s16 *)(free + 2) = 1;
    *(s16 *)(free + 0) = 0;
    return free;
}
