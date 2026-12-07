/** MemCardCallback @ 0x800928C0 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: sets the user callback 0x800AFC08 and returns the previous one
 */
#include "common.h"

/* identical to func_800482A0 (matched), with its names changed by decomp.wtf */
extern s32 D_800AFC08[];

s32 MemCardCallback(s32 arg0) {
    s32 old;

    old = D_800AFC08[0];
    D_800AFC08[0] = arg0;
    return old;
}
