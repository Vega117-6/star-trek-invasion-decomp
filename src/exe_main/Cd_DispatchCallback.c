#include "common.h"
/** Cd_DispatchCallback @ 0x8003FDB8 (SLUS_009.24) [confirmed]
 * Read: if the request lacks flag 0x10 and 0x80056C74 != 1, calls slot +0x18 of the driver for the type (table
 * 0x800699A0) indexed by byte +8 of the request.
 */

s32 D_80056C74;
extern void *D_800699A0[];

void Cd_DispatchCallback(void *arg0, s32 arg1) {
    arg1 = arg1 & 0x10;
    if ((arg1 == 0) && (D_80056C74 != 1)) {
        ((void (*)(void *))((s32 *)D_800699A0[((u8 *)arg0)[8]])[6])(arg0);
    }
}
