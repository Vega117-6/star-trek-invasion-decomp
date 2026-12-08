#include "common.h"
/** Vram_AddPages @ 0x8003C654 (SLUS_009.24) [confirmed]
 * Masks new bits (~0x80056C18 & param) and for each bit 0..31 calls Vram_AddPage, then updates the mask. Called
 * from Game_Main and LoadScreen.
 */

void Vram_AddPage(s32);
s32 D_80056C18;

void Vram_AddPages(s32 arg0) {
    s32 newPages;
    s32 pageIndex;
    s32 bit;

    newPages = ~D_80056C18 & arg0;
    if (newPages != 0) {
        pageIndex = 0;
        do {
            bit = 1 << pageIndex;
            if (newPages & bit) {
                Vram_AddPage(pageIndex);
            }
            pageIndex += 1;
        } while (pageIndex != 0x20);
        D_80056C18 |= newPages;
    }
}
