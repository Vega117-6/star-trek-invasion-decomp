#include "common.h"
/** SpuSetTransferMode @ 0x8004E860 (SLUS_009.24) [confirmed]
 * 0 = DMA, 1 = I/O
 */

extern s32 D_8005644C;
extern s32 D_800564A0;

void SpuSetTransferMode(s32 arg0) {
    s32 var_v0;
    switch (arg0) {
    case 0:
        var_v0 = 0;
        break;
    case 1:
        var_v0 = 1;
        break;
    default:
        var_v0 = 0;
        break;
    }
    D_800564A0 = arg0;
    D_8005644C = var_v0;
}
