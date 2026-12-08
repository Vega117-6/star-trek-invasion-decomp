#include "common.h"
/** Snd_LinkActive @ 0x8003F14C (SLUS_009.24) [confirmed]
 * Read: appends a sound to the active list in a critical section. Only caller: Snd_Play.
 */

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void *D_800697F0;
extern void *D_800697F4[];

void Snd_LinkActive(void *arg0) {
    void **node = arg0;

    node[1] = 0;
    EnterCriticalSection();
    node[2] = D_800697F4[0];
    if (D_800697F4[0] == 0) {
        D_800697F0 = node;
    } else {
        ((void **) D_800697F4[0])[1] = node;
    }
    D_800697F4[0] = node;
    ExitCriticalSection();
}
