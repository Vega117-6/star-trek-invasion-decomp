#include "common.h"
/** Xa_SetVolume @ 0x80041230 (SLUS_009.24) [confirmed]
 * Read: resolves the handle (or 0x80056C48 if 0); if it is an ADPCM/MOVIE request (type >1) not finished, writes
 * the volume (cap 0x7FFF) to params+8.
 */

typedef struct XaCh { u8 pad0[8]; u16 vol; } XaCh;
typedef struct XaVoice { u8 pad0[8]; u8 state8; volatile u8 flags9; u8 pad[6]; XaCh *ch; } XaVoice;
extern XaVoice *Pool_FromHandle();
extern XaVoice *D_80056C48;
void Xa_SetVolume(s32 arg0, u32 vol) {
    XaVoice *v;
    XaCh *ch;
    if (arg0 != 0) {
        v = Pool_FromHandle();
    } else {
        v = D_80056C48;
    }
    if (v != 0 && (v->flags9 & 7) != 2 && v->state8 >= 2) {
        ch = v->ch;
        if ((vol >> 15) & 1) vol = 0x7FFF;
        ch->vol = vol;
    }
}
