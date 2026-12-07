#include "common.h"

extern s32 *D_80056440;

void func_8004E310(s32 arg0) {
    *D_80056440 &= 0xFFF8FFFF;
    if (arg0 != 0) {
        *D_80056440 |= 0x30000;
    } else {
        *D_80056440 |= 0x50000;
    }
}
