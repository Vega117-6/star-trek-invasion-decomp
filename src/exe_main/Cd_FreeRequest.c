#include "common.h"
/** Cd_FreeRequest @ 0x800407D0 (SLUS_009.24) [confirmed]
 * Read: state 2 on the request, Pool_FreeNoLock of the parameters and the request, returns the next one (+4).
 */

typedef struct CdRequest { u8 pad[4]; struct CdRequest *next; u8 pad2; volatile u8 state; u8 pad3[6]; void *buf; } CdRequest;
void Pool_FreeNoLock(void *p);
CdRequest *Cd_FreeRequest(CdRequest *r) {
    CdRequest *next = r->next;
    r->state = 2;
    Pool_FreeNoLock(r->buf);
    Pool_FreeNoLock(r);
    return next;
}
