#include "common.h"
/** Lib_PadInitIntrHandler @ 0x8004B1E8 (SLUS_009.24) [confirmed]
 * Read: sets the two pointers (0x8006BFAC = Lib_PadVSyncHandler, 0x8006BFB0) of the RP handler; only caller
 * PadInitDirect.
 */

extern void *D_8006BFAC[];
extern s32 Lib_PadVSyncHandler(void);
extern s32 func_8004B214(void);

void Lib_PadInitIntrHandler(void) {
    void **p = (void **)((u32)D_8006BFAC >> 31 >> 1 | (u32)D_8006BFAC);
    p[0] = Lib_PadVSyncHandler;
    p[1] = func_8004B214;
    p[-1] = 0;
    p[2] = 0;
}
