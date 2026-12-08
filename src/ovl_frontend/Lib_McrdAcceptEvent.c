#include "common.h"
/** Lib_McrdAcceptEvent @ 0x80091A38 (FRONTEND.OVL) [confirmed]
 * Read: state 0 queues Lib_McrdExistEvent; if the card is new (code 3) _card_clear + _card_load with HW/SW wait;
 * queued by MemCardAccept.
 */

typedef struct McEvent { s32 busy; s32 result; s32 step; s32 chan; } McEvent;
extern volatile McEvent D_800AFBC8;
extern s32 D_800AFBB8;
extern s32 D_800AFBBC;
extern s32 D_800AFBC0;
extern s32 D_800AFBC4;
extern s32 D_800AFBCC;
extern s32 D_800AFBD4;
void Lib_McrdClearEvents(void);
s32 Lib_McrdConvertResult(s32);
s32 Lib_McrdTestSwEvents(void);
s32 Lib_McrdWaitSwEvent(void);
s32 Lib_McrdTestHwEvents(void);
s32 Lib_McrdWaitHwEvent(void);
void Lib_McrdPushEvent(void *);
extern s32 Lib_McrdExistEvent[];
void _card_clear(s32);
void _card_load(s32);

#define RES2(v) { volatile McEvent *e = &D_800AFBC8; e = (volatile McEvent *)((u32)e + ((u32)e >> 30 >> 2 >> 1)); e->result = (v); }
#define RES(v) { volatile McEvent *e = &D_800AFBC8; e = (volatile McEvent *)((u32)e + ((u32)e >> 31 >> 1 >> 1)); e->result = (v); }
s32 Lib_McrdAcceptEvent(s32 *state) {
    s32 *p;
    s32 r;
    s32 dispatch;
    do { do { do { do { do { do { do { do { do { do { do { do { dispatch = *state; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
    switch (dispatch) {
    case 0:
        D_800AFBC0 = 0;
        D_800AFBBC = 0;
        D_800AFBB8 = 0;
        Lib_McrdPushEvent(Lib_McrdExistEvent);
        *state = 10;
        break;
    case 10:
        p = &D_800AFBCC; p = (s32 *)((u32)p >> 31 >> 1 | (u32)p);
        if (p[0] == 0) goto retry;
        if (p[0] != 3) return 1;
        { s32 m = 1; D_800AFBC0 = m; r = p[2]; m <<= r; D_800AFBC4 |= m; }
        Lib_McrdClearEvents();
        _card_clear(p[2]);
        *state = 21;
        break;
    case 21:
        if (Lib_McrdTestHwEvents() == 0) return 0;
        Lib_McrdWaitHwEvent();
        *state = 30;
    case 30:
        Lib_McrdClearEvents();
        _card_load(D_800AFBD4);
        *state += 1;
        break;
    case 31:
        if (Lib_McrdTestSwEvents() == 0) return 0;
        { s32 w = Lib_McrdWaitSwEvent();
        D_800AFBBC = w;
        switch (w) {
        case 0:
            { s32 k = 0; s32 d = D_800AFBC0; if (d != 0) k = d = 3; RES(k); }
            return 1;
        case 1: case 2: case 4:
            if (++D_800AFBB8 < 5) {
            retry:
                *state = 30;
                break;
            }
        default:
            r = D_800AFBBC;
            if (r == 4) { RES2(r); return 1; }
            RES(Lib_McrdConvertResult(r));
            return 1;
        }}
        break;
    }
    return 0;
}
