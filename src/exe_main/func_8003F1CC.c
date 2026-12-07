#include "common.h"

extern void *D_800697F0;
extern void *D_800697F4[];

void func_8003F1CC(void *node) {
    *(void **)((u8 *)node + 0x4) = 0;
    *(void **)((u8 *)node + 0x8) = D_800697F4[0];
    if (D_800697F4[0] == 0) {
        D_800697F0 = node;
    } else {
        *(void **)((u8 *)D_800697F4[0] + 0x4) = node;
    }
    D_800697F4[0] = node;
}
