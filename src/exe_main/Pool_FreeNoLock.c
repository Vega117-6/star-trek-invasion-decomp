/** Pool_FreeNoLock @ 0x8003C434 (SLUS_009.24) [confirmed]
 * Same as Pool_Free without the critical section; used by Cd_FreeRequest, Snd_OnTransferDone, Movie_Stop.
 */
#include "common.h"

typedef struct PoolNode { s16 unk0; s16 tag; struct PoolNode *next; } PoolNode;
PoolNode *D_80056C00;
s32 D_80056C04;
PoolNode *D_80056C08;
void Pool_FreeNoLock(void *p) {
    PoolNode *n = p;
    n->tag = 0;
    n->next = NULL;
    if (D_80056C00 != NULL) {
        D_80056C00->next = p;
        D_80056C00 = p;
    } else {
        D_80056C00 = n;
        D_80056C08 = n;
    }
    D_80056C04--;
}
