/** Movie_StartCdRead @ 0x80090C40 (FRONTEND.OVL) [confirmed]
 * Repeats CdControl(2=CdlSetloc) and CdControl(0xE=CdlSetmode 0x80), then CdRead2 (0x800472D0) until the read
 * starts
 */
#include "common.h"

s32 CdControl(s32, s32, s32);
s32 CdControlB(s32, u8 *, s32);
s32 CdRead2(s32);
void VSync(s32);

void Movie_StartCdRead(s32 arg0) {
    u8 sp10;

retry:
    if (CdControl(2, arg0, 0) == 0) {
        goto retry;
    }
    sp10 = 0x80;
    CdControlB(0xE, &sp10, 0);
    VSync(3);
    if (CdRead2(0x1C0) == 0) {
        goto retry;
    }
}
