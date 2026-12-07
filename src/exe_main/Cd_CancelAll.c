/** Cd_CancelAll @ 0x8003FFB8 (SLUS_009.24) [confirmed]
 * Read: sets flag 8 on all chained requests (+4) and waits for 0x80056C74==0.
 */
#include "common.h"

typedef struct CdNode { u8 pad0[4]; struct CdNode *next; u8 pad1[1]; u8 flags; } CdNode;
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
CdNode *D_80056C48;
volatile s32 D_80056C74;

void Cd_CancelAll(void) {
    CdNode *n;
    EnterCriticalSection();
    if (D_80056C48 == 0) {
        ExitCriticalSection();
        return;
    }
    for (n = D_80056C48; n != 0; n = n->next) {
        n->flags |= 8;
    }
    ExitCriticalSection();
    do {} while (D_80056C74 != 0);
}
