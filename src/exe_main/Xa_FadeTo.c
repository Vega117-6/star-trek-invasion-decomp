#include "common.h"
/** Xa_FadeTo @ 0x80041394 (SLUS_009.24) [confirmed]
 * Read: resolves the handle and, for requests of type >1 not finished, writes target level +5 (cap 0x7F) and
 * step +7 (minimum 1). No direct caller found (probably indirect).
 */

typedef struct XaCh { u8 pad0[5]; u8 vol; u8 pad6; u8 step; } XaCh;
typedef struct XaVoice { u8 pad0[8]; u8 state8; volatile u8 flags9; u8 pad[6]; XaCh *ch; } XaVoice;
extern XaVoice *Pool_FromHandle();
extern XaVoice *D_80056C48;
void Xa_FadeTo(s32 arg0, u8 vol, u8 step) {
    XaVoice *v;
    XaCh *ch;
    if (arg0 != 0) {
        v = Pool_FromHandle();
    } else {
        v = D_80056C48;
    }
    if (v != 0 && (v->flags9 & 7) != 2 && v->state8 >= 2) {
        ch = v->ch;
        if (vol >= 0x80) vol = 0x7F;
        if (step == 0) step = 1;
        ch->step = step;
        ch->vol = vol;
    }
}
