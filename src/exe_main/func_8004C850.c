#include "common.h"

extern s32 Lib_PadRecvByte(void *, s32);
extern void (*D_800563A0)(s32);
extern s32 D_800563D4;
extern s32 D_80056400;
extern s32 D_80056408;

s32 func_8004C850(u8 *arg0) {
    s32 value;
    s32 mode;

    if (D_80056408 != 0) {
        D_800563A0(*(s32 *)(arg0 + 0xC) + 0x1E0);
        D_800563A0(*(s32 *)(arg0 + 0xC) + 0x2D0);
    }
    mode = 0;
    if (arg0[0x36] == 0) {
        mode = D_800563D4;
    }
    value = Lib_PadRecvByte(arg0, mode);
    if (value < 0) {
        return value;
    }
    if (!(value & 0xF0)) {
        return -9;
    }
    D_80056400 = (value & 0xF) * 2;
    if (D_80056400 == 0) {
        D_80056400 = 0x20;
    }
    return 0;
}
