#include "common.h"
/** Pad_InitActuators @ 0x80037980 (SLUS_009.24) [confirmed]
 * Read: for ports 0x00 and 0x10 PadInfoMode, PadSetAct, wait until PadGetState==6, PadSetActAlign(0x80056A74)
 * with VSync(0x1E) in between; also called from MemCard_Stop and the memory card screens.
 */

s16 PadGetState(s32);
s32 PadInfoMode(s32, s32, s32);
void PadSetAct(s32, void *, s32);
void PadSetActAlign(s32, void *);
void VSync(s32);

s32 D_80056A74;
s8 D_80056A7A;
s32 D_80056B94;
s32 D_80056B96;
void Pad_InitActuators(void) {
    if (PadInfoMode(0, 2, 0) != 0) {
        PadSetAct(0, &D_80056B94, 2);
    wait0:
        if (PadGetState(0) != 6) {
            goto wait0;
        }
        PadSetActAlign(0, &D_80056A74);
    }
    VSync(0x1E);
    if (PadInfoMode(0x10, 2, 0) != 0) {
        PadSetAct(0x10, &D_80056B96, 2);
    wait1:
        if (PadGetState(0x10) != 6) {
            goto wait1;
        }
        PadSetActAlign(0x10, &D_80056A74);
    }
    D_80056A7A = 1;
}
