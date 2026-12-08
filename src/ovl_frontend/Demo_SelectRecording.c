#include "common.h"
/** Demo_SelectRecording @ 0x80079BF0 (FRONTEND.OVL) [confirmed]
 * Read: if 0x8005BCFC (demo id 0x100+) is != 0 copies into 0x8005BD0C the entry of table 0x80093934; called from
 * Frontend_Main.
 */

extern s32 D_8005BCFC;
extern s32 D_8005BD0C;
extern s32 D_80093934[];
void Demo_SelectRecording(void) {
    s32 v;
    if (D_8005BCFC == 0) return;
    v = D_8005BCFC - 0x100;
    D_8005BD0C = D_80093934[v];
}
