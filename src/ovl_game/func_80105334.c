#include "common.h"

typedef struct Obj {
    u8 pad0[0xE];
    u16 angle;
    u8 pad10[0x3C - 0x10];
    s32 target;
    u8 pad40[0x54 - 0x40];
    s32 speed;
    u8 pad58[0x5C - 0x58];
    s32 current;
    u8 pad60[0xB8 - 0x60];
    s32 timer;
    u8 padBC[0xCC - 0xBC];
    u8 r;
    u8 g;
    u8 b;
    u8 mode;
    u8 padD0[0xFC - 0xD0];
    s32 flagsA;
    s32 flagsB;
} Obj;

void func_80105334(Obj *obj) {
    s32 remaining;
    obj->angle += obj->speed;
    if (obj->target != obj->current) {
        if ((obj->flagsA & 0x20) == 0) {
            obj->timer = 5;
            obj->r = 0xFF;
            obj->g = 0xFF;
            obj->b = 0xFF;
            obj->mode = 7;
            obj->flagsB |= 0x100000;
            obj->current = obj->target;
        } else {
            obj->timer = 5;
            obj->r = 0x33;
            obj->g = 0xAA;
            obj->b = 0x33;
            obj->mode = 7;
            obj->target = obj->current;
            obj->flagsB |= 0x100000;
        }
    }
    remaining = obj->timer - 1;
    obj->timer = remaining;
    if (remaining <= 0) {
        obj->flagsB &= 0xFFEFFFFF;
    }
}
