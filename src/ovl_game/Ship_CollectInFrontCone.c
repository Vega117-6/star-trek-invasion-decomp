#include "common.h"
/** Ship_CollectInFrontCone @ 0x800B659C (GAME.OVL) [confirmed]
 * Read: ships (+0xfc&0x14)==4 within param_3 (Ship_GetDistance) with dot(axis +0x110/+0x116/+0x11c, normalized
 * direction) >= param_4; (ship, distance) pairs in param_2; caller Ai_IsFrontClearOfCapitalShips.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

s32 Math_DotProduct(s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void *Obj_GetListHead(s32);
s32 Ship_GetDistance(void *, void *);
void Vec3_Sub(s32 *, void *, void *);

s32 Ship_CollectInFrontCone(void *arg0, void **arg1, s32 arg2, s32 arg3) {
    s32 dir[3];
    s32 norm[3];
    void *obj;
    s32 dist;

    obj = Obj_GetListHead(1);
    dir[0] = FIELD(arg0, s16, 0x110);
    dir[1] = FIELD(arg0, s16, 0x116);
    dir[2] = FIELD(arg0, s16, 0x11C);
    if (obj != NULL) {
        do {
            if (FIELD(obj, s8, 0xC) != 0) {
                if ((FIELD(obj, s32, 0xFC) & 0x14) == 4) {
                    if (arg0 != obj) {
                        dist = Ship_GetDistance(arg0, obj);
                        if (arg2 >= dist) {
                            Vec3_Sub(norm, (u8 *)obj + 0x14, (u8 *)arg0 + 0x14);
                            Math_NormalizeVector(norm, norm);
                            if (Math_DotProduct(dir, norm) >= arg3) {
                                *arg1++ = obj;
                                *(s32 *)arg1 = dist;
                                arg1++;
                            }
                        }
                    }
                }
            }
            obj = FIELD(obj, void *, 0x130);
        } while (obj != NULL);
    }
    return 0;
}
