#include "common.h"

typedef struct SpuRegs {
    u8 pad[0x1AA];
    volatile u16 spucnt;
} SpuRegs;

extern s32 D_80056480;
extern SpuRegs *D_80056430;
extern void (*D_80056468)(void);
extern void _spu_Fw1ts(void);
extern void DeliverEvent(u32, s32);

void func_8004DD20(void) {
    u32 i;
    SpuRegs *p;

    if (D_80056480 == 0) {
        _spu_Fw1ts();
    }
    p = D_80056430;
    p->spucnt &= 0xFFCF;
    i = (u32)p >> 31 >> 1;
    if (p->spucnt & 0x30) {
        i++;
compare:
        if (i < 0xF01) {
            u32 active = p->spucnt & 0x30;
            i++;
            if (active) goto compare;
        }
    }
    if (D_80056468 != 0) {
        (*(void (*volatile *)(void))&D_80056468)();
    } else {
        DeliverEvent(0xF0000009, 0x20);
    }
}
