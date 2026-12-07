#include "common.h"

extern void *D_800563E8;
extern void (*D_800563B0)(void);

s32 func_8004B214(void) {
    if ((*(s32 *)((u8 *)D_800563E8 + 4) & 1) == 0) {
        return 0;
    }
    if ((*(s32 *)((u8 *)D_800563E8 + 0) & 1) == 0) {
        return 0;
    }
    if (D_800563B0 != NULL) {
        D_800563B0();
    }
    return 1;
}
