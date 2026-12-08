#include "common.h"
/** Lib_CdReadOnSector @ 0x80046D98 (SLUS_009.24) [confirmed]
 * Read: advances the data pointer, decrements the sector count, at zero restores the callbacks and sends
 * CdControlB(9=Pause) and the user callback 0x8004FB50(2); sector callback of CdRead.
 */

typedef struct CdReadInfo {
    s32 f00; s32 f04; u32 *addr; s32 f0C; s32 size; s32 cnt; s32 f18; s32 f1C;
    s32 pos; s32 oldSync; s32 oldReady; s32 oldData; s32 result;
} CdReadInfo;
extern CdReadInfo D_8004FF10;
extern s32 D_8004FB54;
extern void (*D_8004FB50)(s32, s32);
s32 CdReadyCallback(s32);
s32 CdDataCallback(s32);
s32 CdSyncCallback(s32);
s32 CdControlB(s32, s32, s32);
#define ADDR(T,G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
void Lib_CdReadOnSector(void) {
    volatile CdReadInfo *p = ADDR(volatile CdReadInfo, D_8004FF10);
    p->addr += p->size;
    p->cnt -= 1;
    p->pos += 1;
    if (p->cnt == 0) {
        CdReadyCallback(p->oldReady);
        if (D_8004FB54 & 1) CdDataCallback(p->oldData);
        CdControlB(9, 0, 0);
        CdSyncCallback(p->oldSync);
        if (D_8004FB50 != NULL) D_8004FB50(2, ((CdReadInfo *)p)->result);
    }
}
