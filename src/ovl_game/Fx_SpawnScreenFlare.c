#include "common.h"
/** Fx_SpawnScreenFlare @ 0x8010FA90 (GAME.OVL) [confirmed]
 * Param (screen xy*, color A, color B, viewport). Called 3 times by Weapon_FireProjectilePrimary (0x800B3790,
 * 0x800B380C, 0x800B3888). Ring slot like Fx_SpawnMuzzleFlash but flag +0 = 0 (screen mode): copies 4 bytes from
 * param_1 to +0x24 (xy shorts), size +8 = 0x8C, viewport +6 = param_4, life 4, random angle, colors with 0x2E.
 */

typedef struct {
    u8 bytes[4];
} Fx_Bytes4;

extern s32 D_80121164;
extern u8 D_801206F8[];
extern s32 D_8005695C;

void Fx_SpawnScreenFlare(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    s32 idx;
    u8 *slot;
    s32 seed;
    s32 next;

    idx = D_80121164;
    slot = D_801206F8 + (idx << 6);
    D_80121164 = idx + 1;
    if (idx + 1 >= 10) {
        D_80121164 = 0;
    }
    *(s16 *)slot = 0;
    *(Fx_Bytes4 *)(slot + 0x24) = *(Fx_Bytes4 *)arg0;
    *(s32 *)(slot + 0xC) = arg1;
    slot[0xF] = 0x2E;
    *(s32 *)(slot + 0x10) = arg2;
    slot[0x13] = 0x2E;
    seed = D_8005695C;
    *(s32 *)(slot + 0x8) = 0x8C;
    *(s16 *)(slot + 0x6) = arg3;
    *(s16 *)(slot + 0x2) = 4;
    next = ((s32)-seed >> 3) ^ (seed << 5);
    D_8005695C = next;
    *(s16 *)(slot + 0x4) = (s16)(next & 0xFFF);
}
