#include "common.h"

s32 func_8004C468(u8 *arg0) {
    s32 i;
    s32 j;
    s32 n;
    s32 count;
    s32 t;
    s32 threshold;
    s32 offset;
    s32 ff;
    u8 *p;
    u8 *dst;

    i = 0;
    if (arg0[0xE9] != 0) {
        ff = 0xFF;
        offset = 0;
        do {
            p = *(u8 **)(arg0 + 0x20);
            count = 0;
            for (j = 5; j >= 0; j--) {
                if (*p++ == i) {
                    count = t = count + 1;
                }
            }
            threshold = (*(u8 **)(arg0 + 0x4))[offset + 2];
            p = *(u8 **)(arg0 + 0x20);
            if (threshold == 0) {
                threshold = 1;
            }
            for (j = 0; j < 6; j++) {
                if (*p++ == i) {
                    if (count < threshold) {
                        arg0[0x5D + j] = ff;
                        count--;
                    } else {
                        arg0[0x5D + j] = i;
                    }
                }
            }
            offset += 5;
            i++;
        } while (i < arg0[0xE9]);
    }
    arg0[0x46] = 0xFE;
    return 0;
}
