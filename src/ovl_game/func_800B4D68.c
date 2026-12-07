#include "common.h"

typedef struct {
    s32 pad0[3];
    s16 pad0C;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 pad1[(0x54 - 0x20) / 4];
    s32 unk54;
    s32 unk58;
    s32 pad2;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6C[(0x94 - 0x6C) / 4];
    s32 unk94;
    s32 pad3[(0xA0 - 0x98) / 4];
    s32 unkA0;
    s32 unkA4;
    s32 unkA8;
    s32 unkAC;
    s32 unkB0;
    s32 unkB4;
} Obj;

void func_800B4D68(Obj *o) {
    if (o->unk54 != 0) {
        o->unk14 += (o->unkAC * (o->unk54 >> 8)) >> 12;
        o->unk18 += (o->unkB0 * (o->unk54 >> 8)) >> 12;
        o->unk1C += (o->unkB4 * (o->unk54 >> 8)) >> 12;
        o->unk54 -= o->unk58;
        if (o->unk54 <= 0) {
            o->unk54 = 0;
        }
    }
    if (o->unk94 != 0) {
        o->unkA0 += o->unk60;
        if (o->unkA0 & ~0xFF) {
            o->unkE = (u32)(o->unkA0 & ~0xFF) >> 8;
            o->unkA0 = (u8)o->unkA0;
        }
        o->unkA4 += o->unk64;
        if (o->unkA4 & ~0xFF) {
            o->unk10 = (u32)(o->unkA4 & ~0xFF) >> 8;
            o->unkA4 = (u8)o->unkA4;
        }
        o->unkA8 += o->unk68;
        if (o->unkA8 & ~0xFF) {
            o->unk12 = (u32)(o->unkA8 & ~0xFF) >> 8;
            o->unkA8 = (u8)o->unkA8;
        }
    }
}
