/** Fx_SpawnSpark @ 0x8010BC2C (GAME.OVL) [confirmed]
 * Param (obj, dir*). vel = dir * Rand(3000,0x1068) >> 6; calls Fx_SpawnDebris(obj+0x14, vel, haveModel 0,
 * trailFlag 1, altIdx = Fx_UsesAltExplosionColor(obj), mode 1, scale 0, sortObj obj) and then sets life to
 * Rand(5,15)+0x10 = 0x15..0x1F; returns the slot. Callers: Fx_SpawnSparks, Fx_SpawnHitDebris. The spark is thus
 * a trail of puffs (no primitive of its own).
 */
#include "common.h"

extern s32 Math_RandRange(s32, s32);
extern s16 Fx_UsesAltExplosionColor(void *);
extern s16 *Fx_SpawnDebris(void *, s32 *, s32, s32, s32, s32, s32, void *);

s16 *Fx_SpawnSpark(void *arg0, s32 *arg1) {
    s32 vec[3];
    s16 scale;
    s16 *debris;

    scale = Math_RandRange(0xBB8, 0x1068);
    vec[0] = (arg1[0] * scale) >> 6;
    vec[1] = (arg1[1] * scale) >> 6;
    vec[2] = (arg1[2] * scale) >> 6;
    debris = Fx_SpawnDebris((u8 *)arg0 + 0x14, vec, 0, 1, Fx_UsesAltExplosionColor(arg0), 1, 0, arg0);
    *debris = Math_RandRange(5, 0xF) + 0x10;
    return debris;
}
