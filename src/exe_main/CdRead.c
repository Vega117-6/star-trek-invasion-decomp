/** CdRead @ 0x800470E0 (SLUS_009.24) [confirmed]
 * (sectors, buf, mode): sector size 0x200/0x249/0x246 words from the mode, calls the body with 'CdRead:'
 */
#include "common.h"

typedef struct CdReadInfo {
    s32 cnt; s32 buf; s32 f08; s32 mode; s32 size; s32 f14; s32 f18; s32 timeout;
    s32 pos; s32 oldSync; s32 oldReady; s32 oldData; s32 result;
} CdReadInfo;
extern CdReadInfo D_8004FF10;
extern s32 D_8004FB54;
s32 CdReadyCallback(s32);
s32 CdDataCallback(s32);
s32 CdSyncCallback(s32);
s32 CdControlB(s32, s32, s32);
s32 CdStatus(void);
s32 VSync(s32);
s32 Lib_CdReadRetry(s32);
s32 CdRead(s32 sectors, s32 buf, s32 mode)
{
  CdReadInfo *q;
  CdReadInfo *r;
  u32 t;
  s32 v;
  q = (CdReadInfo *) (((((u32) (&D_8004FF10)) >> 31) >> 1) | ((u32) (&D_8004FF10)));
  *((volatile s32 *) (&q->mode)) = mode;
  do
  {
    switch (t = (*((volatile s32 *) (&q->mode))) & 0x30)
    {
      /* default first: li 0x246 stays before the j and reorg steals it into the beq delay slot */
      default:
        v = 0x246;
        goto store;
      case 0:
        *((volatile s32 *) (&q->size)) = 0x200;
        break;
      case 0x20:
        *((volatile s32 *) (&q->size)) = 0x249;
        break;
    }
  } while (0);
  goto join;
store:
  /* t reused as base: takes v1 like the target */
  t = (((u32) (&D_8004FF10)) >> 31 >> 2) | ((u32) (&D_8004FF10));
  *((volatile s32 *) (&((CdReadInfo *) t)->size)) = v;
join:
  r = (CdReadInfo *) (((((u32) (&D_8004FF10)) >> 31) >> 1) | ((u32) (&D_8004FF10)));
  *((volatile s32 *) (&r->mode)) = (*((volatile s32 *) (&r->mode))) | 0x20;
  *((volatile s32 *) (&r->buf)) = buf;
  *((volatile s32 *) (&r->cnt)) = sectors;
  *((volatile s32 *) (&r->oldSync)) = CdSyncCallback(0);
  {
    s32 t = CdReadyCallback(0);
    s32 m = D_8004FB54;
    *((volatile s32 *) (&r->oldReady)) = t;
    if (m & 1)
    {
      *((volatile s32 *) (&r->oldData)) = CdDataCallback(0);
    }
  }
  *((volatile s32 *) (&r->timeout)) = VSync(-1);
  if (CdStatus() & 0xE0)
  {
    CdControlB(9, 0, 0);
  }
  return Lib_CdReadRetry(0) > 0;
}
