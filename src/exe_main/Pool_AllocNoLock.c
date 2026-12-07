/** Pool_AllocNoLock @ 0x8003C378 (SLUS_009.24) [confirmed]
 * Same as Pool_Alloc without EnterCriticalSection. Only caller: Snd_StreamOnSector (interrupt context).
 */
#include "common.h"

typedef struct PoolNode { s16 unk0; s16 tag; struct PoolNode *next; } PoolNode;
PoolNode *D_80056C00;
s32 D_80056C04;
PoolNode *D_80056C08;
PoolNode *Pool_AllocNoLock(s16 tag) {
    PoolNode *n = D_80056C08;
    if (n == NULL) {
        return NULL;
    }
    D_80056C08 = n->next;
    if (D_80056C08 == NULL) {
        D_80056C00 = NULL;
    }
    n->tag = tag;
    D_80056C04++;
    return n;
}
