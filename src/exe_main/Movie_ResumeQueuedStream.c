#include "common.h"
/** Movie_ResumeQueuedStream @ 0x80041D44 (SLUS_009.24) [confirmed]
 * If the open movie has CD state 3 (waiting to resume), leaves the critical section and restarts the MOVIE head
 * with Cd_StartNext. If the head is of another type, marks it for cancellation (flag 8) under the critical
 * section. Waits until the movie's state 3 changes.
 */

typedef struct { u8 pad[8]; u8 state; volatile u8 flags; } CdReq;
extern CdReq *D_80056C48;
s32 D_80056C90;
s32 Cd_ReadStatus(s32);
void Cd_StartNext(void);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

void Movie_ResumeQueuedStream(void) {
    
    EnterCriticalSection();
    if (D_80056C48 == NULL || D_80056C90 <= 0 || Cd_ReadStatus(D_80056C90) != 3) {
        ExitCriticalSection();
        return;
    }
    if (D_80056C48->state == 1) {
        
        ExitCriticalSection();
        Cd_StartNext();
    } else {
        D_80056C48->flags |= 8;
        
        ExitCriticalSection();
    }
    while (Cd_ReadStatus(D_80056C90) == 3);
}
