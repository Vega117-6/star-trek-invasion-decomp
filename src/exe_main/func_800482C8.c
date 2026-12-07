#include "common.h"

/* identical to func_800482A0 (matched), with its names changed by decomp.wtf */
extern s32 D_8006BF90[];

s32 func_800482C8(s32 arg0) {
    s32 old;

    old = D_8006BF90[0];
    D_8006BF90[0] = arg0;
    return old;
}
