/** Snd_CalcPitch @ 0x8003ECF4 (SLUS_009.24) [confirmed]
 * Read: note = base-root + (param>>7) + 0x3C; frequency from table 0x8004F984 with interpolation on the low 7
 * bits. Only caller: Snd_SetPitch.
 */
#include "common.h"

extern u16 D_8004F984[];
extern u16 D_8004F986[];
extern u16 D_8004FA2C;

typedef struct {
    u8 pad0[2];
    u8 note;
    u8 base;
    u16 pitch;
} SndVoice;

void Snd_CalcPitch(SndVoice *v, s32 tune) {
    s32 unused[4];
    s32 idx;
    s32 frac;
    s16 t;

    t = tune;
    idx = v->note - v->base + (s16)((t >> 7) + 0x3C);
    if (idx >= 0x54) {
        v->pitch = D_8004FA2C;
    } else if (idx <= 0) {
        v->pitch = D_8004F984[0];
    } else {
        frac = tune & 0x7F;
        if (frac == 0) {
            v->pitch = D_8004F984[idx];
        } else if (t < 0) {
            u16 lo = D_8004F984[idx];
            v->pitch = lo;
            lo += ((D_8004F986[idx] - lo) * ((tune + 0x80) & 0x7F)) >> 7;
            v->pitch = lo;
        } else {
            u16 lo2 = D_8004F984[idx];
            v->pitch = lo2;
            lo2 += ((D_8004F986[idx] - lo2) * frac) >> 7;
            v->pitch = lo2;
        }
    }
}
