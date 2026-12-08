#include "common.h"
/** Lib_PadSetActAlign @ 0x8004C3E4 (SLUS_009.24) [confirmed]
 * Read: if DAT_800563A4() == 0 sets +0x46=1, callbacks +0x14/+0x18 and the value +0x20; only caller
 * PadSetActAlign.
 */

extern s32 (*D_800563A4)();
extern s32 func_8004C44C;
extern s32 func_8004C468;
s32 Lib_PadSetActAlign(void *arg0, s32 arg1) {
    if (D_800563A4(arg0, arg1) != 0) return 0;
    *(s8 *)((u8 *)arg0 + 0x46) = 1;
    *(void **)((u8 *)arg0 + 0x14) = &func_8004C44C;
    *(s32 *)((u8 *)arg0 + 0x20) = arg1;
    *(void **)((u8 *)arg0 + 0x18) = &func_8004C468;
    return 1;
}
