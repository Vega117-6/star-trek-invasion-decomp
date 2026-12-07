/** Cd_AbortCurrent @ 0x8003FF04 (SLUS_009.24) [confirmed]
 * Read: if the CD is busy (0x80056C74) sets flag 0x10 on the head request, waits for idle and calls the abort
 * callback 0x80056C7C. Only caller: Cd_Pause.
 */
#include "common.h"

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
void *D_80056C48;
volatile s32 D_80056C74;
void (*D_80056C7C)(void *);

void Cd_AbortCurrent(void) {
    if (D_80056C74 != 0) {
        EnterCriticalSection();
        if (D_80056C48 == NULL) {
            ExitCriticalSection();
            return;
        }
        ((volatile u8 *)D_80056C48)[9] = ((u8 *)D_80056C48)[9] | 0x10;
        ExitCriticalSection();
        while (D_80056C74 != 0) {}
        D_80056C7C(D_80056C48);
    }
}
