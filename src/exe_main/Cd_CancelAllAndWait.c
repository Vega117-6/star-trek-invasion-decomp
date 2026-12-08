#include "common.h"
/** Cd_CancelAllAndWait @ 0x8003FE14 (SLUS_009.24) [confirmed]
 * Read: hook 0x80056C64 if present, Cd_CancelAll, then spins while Cd_GetQueueState()!=0. Many callers (main,
 * Res_Init, frontend screens).
 */

void (*D_80056C64)(void);
void Cd_CancelAll(void);
s32 Cd_GetQueueState(void);
void Cd_CancelAllAndWait(void) {
    if (D_80056C64 != NULL) {
        D_80056C64();
    }
    Cd_CancelAll();
    while (Cd_GetQueueState() != 0) {
    }
}
