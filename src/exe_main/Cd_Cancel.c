#include "common.h"
/** Cd_Cancel @ 0x80040030 (SLUS_009.24) [confirmed]
 * Read: flag 8 on the request (handle resolved with Pool_FromHandle, or the head) and, if it is the one in
 * progress, waits for state 2. Many callers (audio menu, Movie_Stop, Music_Play).
 */

void *D_80056C48;

void *Pool_FromHandle(s32);
void EnterCriticalSection(void);
void ExitCriticalSection(void);

void Cd_Cancel(s32 arg0) {
    volatile u8 *req;

    if (arg0 != 0) {
        req = Pool_FromHandle(arg0);
    } else {
        req = D_80056C48;
    }
    if (req != NULL) {
        EnterCriticalSection();
        req[9] = req[9] | 8;
        ExitCriticalSection();
        if (req == D_80056C48) {
            while ((req[9] & 7) != 2) {
            }
        }
    }
}
