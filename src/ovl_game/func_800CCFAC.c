/** Snd_StartBorgAmbience @ 0x800CCFAC (GAME.OVL) [confirmed]
 * Read: Obj_Create, random timer 0..0x1E, callback Snd_UpdateBorgAmbience; sole caller Borg_UpdateState3.
 */
#include "common.h"

typedef struct Obj { u8 pad[0x48]; void (*update)(struct Obj *); u8 pad2[8]; s32 timer; } Obj;
Obj *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Math_RandRange(s32 lo, s32 hi);
void Snd_UpdateBorgAmbience(Obj *o);
Obj *Snd_StartBorgAmbience(void) {
    Obj *o = Obj_Create(0, 0, 0, 0, 1);
    o->timer = Math_RandRange(0, 30);
    o->update = Snd_UpdateBorgAmbience;
    return o;
}
