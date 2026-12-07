/** Cd_CallIdleHook @ 0x8003FE54 (SLUS_009.24) [confirmed]
 * Read: calls the hook 0x80056C54 if non-null. Called next to Cd_CancelAllAndWait.
 */
#include "common.h"

void (*D_80056C54)(void);
void Cd_CallIdleHook(void) {
    if (D_80056C54 != NULL) {
        D_80056C54();
    }
}
