/** Snd_FreeType0 @ 0x8003F73C (SLUS_009.24) [confirmed]
 * Entry 0 of the free table 0x8004FA5C read from the executable: Snd_UnlinkActive and Pool_FreeNoLock of the
 * sound.
 */
#include "common.h"

s32 Snd_UnlinkActive(void *);
void Pool_FreeNoLock(void *);
s32 Snd_FreeType0(void *v) {
    s32 r;
    r = Snd_UnlinkActive(v);
    Pool_FreeNoLock(v);
    return r;
}
