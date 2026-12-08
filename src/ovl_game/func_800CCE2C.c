#include "common.h"
/** Snd_StartAmbientExplosions @ 0x800CCE2C (GAME.OVL) [confirmed]
 * Read: Obj_Create, two random timers (0..0x1E) at +0x54/+0x58, callback Snd_UpdateAmbientExplosions; sole
 * caller Borg_UpdateEscapeSequence.
 */

typedef struct Obj { u8 pad[0x48]; void (*update)(struct Obj *); u8 pad2[8]; s32 timer; s32 timer2; } Obj;
Obj *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 Math_RandRange(s32 lo, s32 hi);
void Snd_UpdateAmbientExplosions(Obj *o);
Obj *Snd_StartAmbientExplosions(void) {
    Obj *o = Obj_Create(0, 0, 0, 0, 1);
    o->timer = Math_RandRange(0, 30);
    o->timer2 = Math_RandRange(0, 30);
    o->update = Snd_UpdateAmbientExplosions;
    return o;
}
