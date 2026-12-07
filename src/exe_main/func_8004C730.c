#include "common.h"

extern s32 (*D_800563A0)(void *);
extern s32 D_80056408;
void Lib_PadSendByte(void *pad, s32 value);
void func_8004C730(u8 *pad) {
    s32 r = D_800563A0(pad);
    s8 *f = *(s8 **)(pad + 0x3C);
    D_80056408 = r;
    *f = 0;
    Lib_PadSendByte(pad, -2);
}
