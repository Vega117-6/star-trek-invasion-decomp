#include "common.h"

void Vram_FreePage(s32);
s32 D_80056C18;

void func_8003C6DC(s32 arg0) {
    s32 toFree;
    s32 pageIndex;
    s32 bit;

    toFree = D_80056C18 & arg0;
    if (toFree != 0) {
        pageIndex = 0;
        do {
            bit = 1 << pageIndex;
            if (toFree & bit) {
                Vram_FreePage(pageIndex);
            }
            pageIndex += 1;
        } while (pageIndex != 0x20);
        D_80056C18 ^= toFree;
    }
}
