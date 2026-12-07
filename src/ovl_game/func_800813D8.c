/** Ai_UpdatePathAimPoint @ 0x800813D8 (GAME.OVL) [confirmed]
 * Writes obj+0x54+0x38 = current sample (Ai_GetPathPoint on obj+0x54+0x12) and obj+0x54+0x28 = direction to the
 * next sample (normalized + point); for capitals (obj+0xFC&0x100000) the direct next sample. Callers
 * Ai_FollowPath, Ai_StartPathFlight, Ai_OrderFollowPath.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

extern void Ai_GetPathPoint(void *, void *, s32, void *);
extern void Math_NormalizeVector(void *, void *);
extern void Vec3_AddInPlace(void *, void *);
extern void Vec3_Sub(void *, void *, void *);

void Ai_UpdatePathAimPoint(void *arg0, void *arg1) {
    s32 cur[3];
    s32 nxt[3];
    u8 idx;

    Ai_GetPathPoint(FIELD(FIELD(arg0, void *, 0), void *, 0x7C), (u8 *)arg1 + 0x38, FIELD(arg1, u8, 0x12), arg1);
    if (!(FIELD(arg0, s32, 0xFC) & 0x100000)) {
        idx = FIELD(arg1, u8, 0x12);
        if (idx < 0x1F) {
            Ai_GetPathPoint(FIELD(FIELD(arg0, void *, 0), void *, 0x7C), nxt, idx + 1, arg1);
            Ai_GetPathPoint(FIELD(FIELD(arg0, void *, 0), void *, 0x7C), cur, FIELD(arg1, u8, 0x12), arg1);
            Vec3_Sub((u8 *)arg1 + 0x28, nxt, cur);
            Math_NormalizeVector((u8 *)arg1 + 0x28, (u8 *)arg1 + 0x28);
            Vec3_AddInPlace((u8 *)arg1 + 0x28, nxt);
        }
    } else {
        idx = FIELD(arg1, u8, 0x12);
        Ai_GetPathPoint(FIELD(FIELD(arg0, void *, 0), void *, 0x7C), (u8 *)arg1 + 0x28, idx + ((idx + 1) < 0x20), arg1);
    }
}
