/** Ovl_AlignHeapAfterOverlay @ 0x80019344 (SLUS_009.24) [confirmed]
 * called from main: checked arithmetically that 0x8004F95C becomes ceil((p-0x8006C268)/0x800)*0x800+0x8006C268
 * and 0x8004F960 (remaining size) drops by the same difference.
 */
#include "common.h"

extern s32 D_8004F95C;
extern s32 D_8004F960;
extern u8 D_8006C268[];

void Ovl_AlignHeapAfterOverlay(void) {
    s32 base = D_8004F95C;
    s32 size = D_8004F960;
    s32 aligned = (((base - (s32)D_8006C268) + 0x7FF) & -0x800) + (s32)D_8006C268;
    D_8004F95C = aligned;
    D_8004F960 = base + size - aligned;
}
