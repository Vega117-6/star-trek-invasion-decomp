#include "common.h"
/** Debris_IsOutOfRange @ 0x8008815C (GAME.OVL) [confirmed]
 * Verified: Math_ApproxDistance3 distance between param_1 (player ship) and the debris param_2; returns 1 if >
 * 1000000, or if >= 300001 and the visibility byte param_2+10+viewport index is 0 (index = param_1==0x80115ED8
 * except DAT_80058dca==1 where it is 0: viewport logic unclear); the normalized vector computed is not used.
 * Called only by Debris_UpdateDrift
 */

s32 Math_ApproxDistance3(s32, s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
extern s16 D_80058DCA;
extern s32 D_80115ED8;

s32 Debris_IsOutOfRange(void *arg0, void *arg1) {
    s32 vec[3];
    s32 dist;
    s32 selfOffset;

    vec[0] = *(s32 *)((u8 *)arg0 + 0x14) - *(s32 *)((u8 *)arg1 + 0x14);
    vec[1] = *(s32 *)((u8 *)arg0 + 0x18) - *(s32 *)((u8 *)arg1 + 0x18);
    vec[2] = *(s32 *)((u8 *)arg0 + 0x1C) - *(s32 *)((u8 *)arg1 + 0x1C);
    dist = Math_ApproxDistance3(vec[0], vec[1], vec[2]);
    Math_NormalizeVector(vec, vec);
    selfOffset = 0;
    if (D_80058DCA != 1) {
        selfOffset = (s32)arg0 == D_80115ED8;
    }
    if (dist > 0xF4240 || (dist > 0x493E0 && *((u8 *)arg1 + selfOffset + 0xA) == 0)) {
        return 1;
    }
    return 0;
}
