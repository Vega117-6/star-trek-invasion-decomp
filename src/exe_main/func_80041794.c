#include "common.h"

extern u8 D_8004FAA9[];

void func_80041794(s32 arg0) {
    u8 value;
    u8 *flag;

    if (arg0 == 1) {
        flag = D_8004FAA9;
        value = flag[0] & 0x7F;
        goto block_store;
    }
    if (arg0 == 2) {
        flag = D_8004FAA9;
        value = flag[0] | 0x80;
block_store:
        flag[0] = value;
    }
}
