#include "common.h"
/** Pool_Free @ 0x8003C3BC (SLUS_009.24) [confirmed]
 * Zeroes tag +2 and next +4, appends to the tail 0x80056C00 in a critical section, decrements 0x80056C04.
 */

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
void *D_80056C00;
s32 D_80056C04;
void *D_80056C08;

void Pool_Free(u8 *arg0) {
    u8 *node;

    node = arg0;
    *(s16 *)(node + 2) = 0;
    *(void **)(node + 4) = 0;
    EnterCriticalSection();
    if (D_80056C00 != 0) {
        *(void **)((u8 *)D_80056C00 + 4) = node;
        D_80056C00 = node;
    } else {
        D_80056C00 = node;
        D_80056C08 = node;
    }
    D_80056C04 -= 1;
    ExitCriticalSection();
}
