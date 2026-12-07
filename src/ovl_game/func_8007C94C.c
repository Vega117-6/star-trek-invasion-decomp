/** Ship_ScanHardpointsNoOp @ 0x8007C94C (GAME.OVL) [confirmed]
 * Math_LowestSetBit(param_3), then a loop up to the hardpoint number of the type (type+0x2C) with empty body: no
 * effect, original purpose lost; callers Pickup_ApplyCloak/Stun/Decoy
 */
#include "common.h"

extern u8 *D_8011C2FC;
s32 Math_LowestSetBit(s32);

void Ship_ScanHardpointsNoOp(void **arg0, s32 arg1, s32 arg2) {
    s32 unused[2];
    s32 i;
    s32 n;
    s32 count;
    u8 kind;
    u8 *entry;

    Math_LowestSetBit(arg2);
    kind = *(u8 *)((u8 *)*(void **)((u8 *)*arg0 + 0x50) + 0x1A);
    entry = D_8011C2FC + kind * 0x44;
    count = entry[0x2C];
    i = 0;
    if (count > 0) {
        n = count;
        do {
            i += 1;
        } while (i < n);
    }
}
