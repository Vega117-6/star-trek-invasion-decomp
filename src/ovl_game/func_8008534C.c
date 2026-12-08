#include "common.h"
/** Ship_FindAttachedByModel @ 0x8008534C (GAME.OVL) [confirmed]
 * Read: scans ship+0x144 nodes (stride 0x10, count 8005c9c0[type*100]) and returns the attached entity (+4) with
 * +0xc == param_2; caller Boss_Update.
 */

extern s16 D_8005C9C0;

void *Ship_FindAttachedByModel(void *arg0, s32 arg1) {
    s32 unused[2];
    s32 count;
    s32 limit;
    s32 i;
    u8 *entry;
    void *obj;

    count = *(s16 *) ((u8 *) &D_8005C9C0 + *(s16 *) ((u8 *) arg0 + 0x160) * 0x64);
    i = 0;
    if (count > 0) {
        limit = count;
        entry = *(u8 **) ((u8 *) arg0 + 0x144);
        do {
            obj = *(void **) (entry + 4);
            if (obj != NULL) {
                i++;
                if (*(s32 *) ((u8 *) obj + 0xC) == arg1) {
                    return obj;
                }
            } else {
                i++;
            }
            entry += 0x10;
        } while (i < limit);
    }
    return NULL;
}
