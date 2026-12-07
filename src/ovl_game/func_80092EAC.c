/** Fx_UpdatePeriodicWreckage @ 0x80092EAC (GAME.OVL) [confirmed]
 * Verified: timer +0x64 which, when <1, does +0x60 times: random ship of the set, position (+0x14 or reference
 * +0x1C), Fx_SpawnWreckageChunk(pos,+0x68,DAT_8011A190,+0x6C,-1); then reloads +0x64 = +0x58 +
 * +0x5C*Rand(1,4)*30.
 */
#include "common.h"

typedef struct Def { u8 pad[9]; u8 count; u8 pad2[2]; s32 first; } Def;
typedef struct Sub { u8 pad[0x14]; s32 pos[3]; } Sub;
typedef struct Ent { u8 pad[8]; s32 pos[3]; s32 pad2[2]; Sub *sub; } Ent;
typedef struct Wreck {
    Def *def;
    s32 interval;
    s32 step;
    s32 chunks;
    s32 timer;
    s32 arg5;
    s32 arg6;
} Wreck;
typedef struct Obj { u8 pad[0x54]; Wreck w; } Obj;
extern Ent **D_80115F94;
extern s16 D_8011A190;
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Math_CopyVector(void *src, void *dst);
extern void Fx_SpawnWreckageChunk(void *pos, s32 a, s32 b, s32 c, s32 d);

void Fx_UpdatePeriodicWreckage(Obj *obj) {
    Wreck *w = &obj->w;
    s16 i;
    s32 pos[3];
    Ent *ent;
    void *src;
    s32 r;

    w->timer--;
    if (w->timer > 0) {
        return;
    }
    for (i = 0; i < w->chunks; i++) {
        ent = D_80115F94[w->def->first + (s16)Math_RandRange(0, w->def->count - 1)];
        if (ent->sub != 0) {
            src = &ent->sub->pos;
        } else {
            src = &ent->pos;
        }
        Math_CopyVector(src, pos);
        Fx_SpawnWreckageChunk(pos, w->arg5, D_8011A190, w->arg6, -1);
    }
    w->timer = w->interval;
    r = Math_RandRange(1, 4) * 30;
    w->timer += w->step * r;
}
