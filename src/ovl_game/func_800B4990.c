/** Mission_GetShieldDamagePercent @ 0x800B4990 (GAME.OVL) [confirmed]
 * As the hull but shields +0x38 and maximum descriptor +0x18c or class +0xc (if max=0 uses 1, the hull does
 * not); returns 100 - shields*100/max. Callers Mission_OnShipHit and Mission_AccumulateDamagePercent.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void *D_8011C2FC;
s32 Ai_IsPlacedObjectAlive(void *obj);

s32 Mission_GetShieldDamagePercent(void *arg0) {
    s32 result = 0;
    void *a1;
    void *a2;
    u8 *shipEntry;
    s32 divisor;
    s32 count;

    if (Ai_IsPlacedObjectAlive(arg0) << 16) {
        a1 = FIELD(arg0, void *, 0x1C);
        a2 = FIELD(a1, void *, 0);
        shipEntry = (u8 *)D_8011C2FC + FIELD(a2, s16, 0xC8) * 0x44;
        if (FIELD(a1, s32, 0xFC) & 0x80000) {
            divisor = FIELD(a2, s32, 0x18C);
        } else {
            divisor = FIELD(shipEntry, s16, 0xC);
        }
        if (divisor == 0) {
            divisor = 1;
        }
        count = FIELD(a1, s32, 0x38);
        if (count <= 0) {
            count = 0;
        } else if (divisor < count) {
            count = divisor;
        }
        result = 0x64 - ((((count * 2 + count) * 8 + count) * 4) / divisor);
    }
    return result;
}
