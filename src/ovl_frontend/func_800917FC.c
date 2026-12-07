/** Lib_McrdExistEvent @ 0x800917FC (FRONTEND.OVL) [confirmed]
 * Read: state machine (10/11) of libmcrd: _card_info, test and wait for SW events, Lib_McrdConvertResult;
 * retries up to 5 times; queued by MemCardExist.
 */
#include "common.h"

typedef struct McEvent { s32 busy; s32 result; s32 step; s32 chan; } McEvent;
extern volatile McEvent D_800AFBC8;
extern s32 D_800AFBB0;
extern s32 D_800AFBB4;
extern s32 D_800AFBC4;
extern s32 D_800AFBD4;
void Lib_McrdClearEvents(void);
s32 Lib_McrdConvertResult(s32);
s32 Lib_McrdTestSwEvents(void);
s32 Lib_McrdWaitSwEvent(void);
void _card_info(s32);

s32 Lib_McrdExistEvent(s32 *state)
{
  s32 *c;
  s32 r;
  switch (*state)
  {
    case 0:
      D_800AFBB4 = 0;
      D_800AFBB0 = 0;
      *state = 10;

    case 10:
      Lib_McrdClearEvents();
      _card_info(D_800AFBD4);
      *state += 1;
      break;

    case 11:
      r = Lib_McrdTestSwEvents() == 0;
      if (r)
    {
      return 0;
    }
      D_800AFBB4 = Lib_McrdWaitSwEvent();
      switch (D_800AFBB4)
    {
      case 4:
      {
        volatile McEvent *p = &D_800AFBC8;
        p = (volatile McEvent *) (((u32) p) + (((((u32) p) >> 31) >> 1) >> 1));
        p->result = Lib_McrdConvertResult(4);
      }
        return 1;

      case 0:
        c = &D_800AFBD4;
        c = (s32 *) (((u32) c) + (((((u32) c) >> 31) >> 1) >> 1));
      {
        s32 m = 1 << (*c);
        if ((D_800AFBC4 & m) == 0)
        {
          D_800AFBB4 = 4;
        }
      }
        r = Lib_McrdConvertResult(D_800AFBB4);
      {
        volatile McEvent *q = (volatile McEvent *) (c - 3);
        q = (volatile McEvent *) (((u32) q) + (((((u32) q) >> 31) >> 1) >> 1));
        q->result = r;
      }
        return 1;

      case 1:

      case 2:
        if ((++D_800AFBB0) < 5)
      {
        *state = 10;
        return 0;
      }
        break;

    }

      c = &D_800AFBD4;
      c = (s32 *) (((u32) c) + (((((u32) c) >> 31) >> 1) >> 1));
    {
      s32 a;
      s32 m;
      s32 g;
      s32 s;
      do { m = 1; } while (0); s = *c; a = D_800AFBB4; m <<= s; do { } while (0); g = D_800AFBC4; D_800AFBC4 = g & ~m;
      c -= 3;
      ((volatile McEvent *) c)->result = Lib_McrdConvertResult(a);
      return 1;
    }
      c -= 3;
      ((volatile McEvent *) c)->result = Lib_McrdConvertResult(D_800AFBB4);
      return 1;

  }

  return 0;
}
