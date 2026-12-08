#include "common.h"
/** Fx_AllocDebrisSlot @ 0x8010B6CC (GAME.OVL) [confirmed]
 * Ring of 18 slots of 0x114 at 0x80121178 (index 0x80121170, wraps beyond 0x11): on the chosen slot, if it had
 * an attached object (+0x100) clears bit 2 of obj+0x104 and zeroes +0x100; then zeroes life (+6 of each) of the
 * 16 puffs of the trail (+0x38, stride 0xC). Returns the pointer to the slot. Callers: Fx_AttachDamageTrail,
 * Fx_SpawnDebris.
 */

extern s32 D_80121170;
extern s32 D_80121178;

void *Fx_AllocDebrisSlot(void) {
    u8 *slot;
    u8 *old;
    u8 *p;
    s32 next;
    s32 i;

    slot = (u8 *)(D_80121178 + D_80121170 * 0x114);
    old = *(u8 **)(slot + 0x100);
    if (old != NULL) {
        *(s32 *)(old + 0x104) &= ~2;
    }
    next = D_80121170 + 1;
    *(u8 **)(slot + 0x100) = NULL;
    D_80121170 = next;
    if (next >= 0x12) {
        D_80121170 = 0;
    }
    p = slot + 0x38;
    i = 0xF;
    do {
        *(s16 *)(p + 6) = 0;
        i -= 1;
        p += 0xC;
    } while (i >= 0);
    return slot;
}
