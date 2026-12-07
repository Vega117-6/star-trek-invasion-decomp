#include "common.h"

void func_8004C5C8(u8 *p) {
    s32 t;
    t = p[0x46];
    switch (t) {
    case 2:
        p[0x36] = 0x44;
        *(u8 **)(p + 0x2C) = p + 0x51;
        p[0x35] = t;
        return;
    case 3:
        p[0x36] = 0x4D;
        *(u8 **)(p + 0x2C) = p + 0x5D;
        p[0x35] = 6;
        return;
    }
}
