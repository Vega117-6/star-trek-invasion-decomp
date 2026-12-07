#include "common.h"

extern s32 D_800563BC;
extern s32 D_800563D4;
s32 func_8004AC80(s32 arg0) {
    if (D_800563D4 != 0) {
        return *(u8 *)((((arg0 >> 4) * 15) << 4) + D_800563BC + 0xE8) == 8;
    }
    return 0;
}
