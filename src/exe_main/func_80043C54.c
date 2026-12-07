#include "common.h"

extern void *D_8004FB34;

s32 func_80043C54(void) {
    volatile s32 count;
    s32 unused[2];

    *(s16 *)((u8 *)D_8004FB34 + 0xA) = 0;
    count = 10;
    count = count - 1;
    if (count != -1) {
        do {
            count = count - 1;
        } while (count != -1);
    }
    return 0;
}
