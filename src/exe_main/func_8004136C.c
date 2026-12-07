#include "common.h"

extern s32 D_80056C70;
s32 func_8004136C(s32 arg0, s32 arg1) {
    if (((arg1 & 0x10) | D_80056C70) == 0) {
        if (arg0 == 2) {
            return 0;
        }
    }
    return 1;
}
