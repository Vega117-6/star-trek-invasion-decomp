/** MemCardStop @ 0x80091754 (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: closes the events (Lib_McrdCloseEvents)
 */
#include "common.h"

extern volatile s32 D_800AFBC8[];
extern s32 VSyncCallbacks(s32, s32);
extern s32 Lib_McrdCloseEvents(void);
void MemCardStop(void) {
    while (D_800AFBC8[0] != 0) {}
    VSyncCallbacks(7, 0);
    Lib_McrdCloseEvents();
}
