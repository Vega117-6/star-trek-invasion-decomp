#include "common.h"

extern void Lib_PadRecvByte(void *pad, u8 value);
extern void (*D_800563A0)(s32);
extern void (*D_800563B4)(void);
extern void (*D_800563B8)(void);
extern s32 D_800563C4;
extern s32 D_800563C8;
extern s32 D_800563D8;
extern s32 D_80056408;
void func_8004C778(u8 *pad) {
    if (D_800563C8 == D_800563D8 && D_800563C4 != 0) {
        D_800563B8();
        D_800563B4();
    }
    if (D_80056408 != 0) {
        D_800563A0(*(s32 *)(pad + 0xC));
        D_800563A0(*(s32 *)(pad + 0xC) + 0xF0);
    }
    if (!*(volatile u8 *)(pad + 0x36)) { Lib_PadRecvByte(pad, 0x42); } else { Lib_PadRecvByte(pad, pad[0x36]); }
}
