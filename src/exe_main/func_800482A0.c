#include "common.h"

extern s32 D_8006BF88[];

s32 func_800482A0(s32 arg0) {
    s32 old;

    old = D_8006BF88[0];
    D_8006BF88[0] = arg0;
    return old;
}
