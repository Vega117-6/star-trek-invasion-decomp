/** Ship_CollectInRange @ 0x800B50DC (GAME.OVL) [confirmed]
 * Read: live ships with +0x3c>0, +0xfc&0x10==0, &0x4002004 !=0, side filter param_4 (0 all, 1 bit 0x4000 free, 2
 * set), distance (+12000 if 0x100) <= param_2; array param_3; callers Vortex_* and
 * Weapon_FireChargedEnhancedPol.
 */
#include "common.h"

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

void *Obj_GetListHead(s32);
s32 Ship_GetDistance(s32, void *);

s32 Ship_CollectInRange(s32 arg0, s32 arg1, void **arg2, s32 arg3) {
    s32 count;
    void *obj;
    s32 flags;
    s32 dist;

    count = 0;
    obj = Obj_GetListHead(1);
    if (obj != NULL) {
        do {
            if (FIELD(obj, s8, 0xC) != 0 && FIELD(obj, s32, 0x3C) > 0) {
                flags = FIELD(obj, s32, 0xFC);
                if (!(flags & 0x10) && (flags & 0x04002004)) {
                    if (arg3 == 0 || (arg3 == 1 && !(flags & 0x4000)) || (arg3 == 2 && (flags & 0x4000))) {
                        dist = Ship_GetDistance(arg0, obj);
                        if (FIELD(obj, s32, 0xFC) & 0x100) {
                            dist += 0x2EE0;
                        }
                        if (arg1 >= dist) {
                            count++;
                            *arg2 = obj;
                            arg2 = (void **)((u8 *)arg2 + 4);
                        }
                    }
                }
            }
            obj = FIELD(obj, void *, 0x130);
        } while (obj != NULL);
    }
    return count;
}
