#include "common.h"
/** Snd_Play @ 0x8003E7D8 (SLUS_009.24) [confirmed]
 * Read: Snd_FindSample(bank 0x80069980, id), Pool_Alloc(5), sets type/volume, Snd_ApplyPan and starts with the
 * driver from table 0x8004FA50[type]; returns the handle. Many callers.
 */

extern void *D_80069980[];
extern s32 (*D_8004FA50[])(void *, void *, void *);
typedef struct Sample { u16 pad0; u16 kind; u16 size; } Sample;
typedef struct Voice { s32 link; u8 pad4[8]; s16 kind; s16 f0E; s16 f10; s16 pad12; s32 f14; } Voice;
extern Sample *Snd_FindSample(void *tab, u16 id);
extern Voice *Pool_Alloc(s32 n);
extern void Pool_Free(Voice *v);
extern void Snd_ApplyPan(Voice *v, s32 pan);
extern void Snd_LinkActive(Voice *v);

s32 Snd_Play(s32 id, s32 pan) {
    Sample *sample;
    Voice *v;
    s32 r;
    if (id == 0) return 0;
    sample = Snd_FindSample(D_80069980, id);
    if (sample == 0) return 0;
    v = Pool_Alloc(5);
    if (v == 0) return 0;
    v->kind = sample->kind;
    v->f10 = sample->size >> 1;
    Snd_ApplyPan(v, pan);
    v->f0E = 8;
    v->f14 = -1;
    r = D_8004FA50[v->kind](D_80069980, sample, v);
    if (r == 1) {
        Snd_LinkActive(v);
        return v->link;
    }
    Pool_Free(v);
    return 0;
}
