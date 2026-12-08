#include "common.h"
/** Tractor_PlayContactEffect @ 0x8008C950 (GAME.OVL) [confirmed]
 * Snd_PlayAtPosition(p3,0), light Fx_SpawnExplosionAtPoint(p2,0,0x808080) and jet Fx_SpawnParticlesDir color
 * 0x114181 along p2->p3; called by Tractor_UpdateShipLink and Tractor_UpdateLink after killing a projectile.
 */

extern void Snd_PlayAtPosition(void *, s32);
extern void Fx_SpawnExplosionAtPoint(void *, s32, s32);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void Fx_SpawnParticlesDir(void *, s32 *, s32, s32, s32);

void Tractor_PlayContactEffect(void *unused, s32 *arg1, s32 *arg2) {
    s32 vec[3];

    Snd_PlayAtPosition(arg2, 0);
    Fx_SpawnExplosionAtPoint(arg1, 0, 0x808080);
    vec[0] = arg2[0] - arg1[0];
    vec[1] = arg2[1] - arg1[1];
    vec[2] = arg2[2] - arg1[2];
    Math_NormalizeVector(vec, vec);
    Fx_SpawnParticlesDir(arg1, vec, 0x114181, 0xE, 0x100);
}
