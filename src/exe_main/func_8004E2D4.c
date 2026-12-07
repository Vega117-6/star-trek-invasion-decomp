#include "common.h"

extern volatile u16 *D_80056430;
extern s32 D_80056458;

s32 func_8004E2D4(s32 offset, s32 mode) {
    u16 v;

    v = D_80056430[offset];
    if (mode == -1) {
        return v;
    }
    return v << D_80056458;
}
