/** Proj_DefaultImpact @ 0x80074808 (GAME.OVL) [confirmed]
 * Value written to +0x54 by Proj_Alloc; receives projectile, target and point: normalizes direction and velocity
 * and computes the reflection (result unused), and only if type +1!=0 and target +0xfc&0x4000000 generates
 * Fx_SpawnSparkBurst(0x10), Fx_SpawnExplosionAtPoint and Asteroid_SpawnFragments(point,1,300,0x3c,0x129): impact
 * effect on an asteroid.
 */
#include "common.h"

extern void Asteroid_SpawnFragments(void *, s32, s32, s32, s32);
extern void Fx_SpawnExplosionAtPoint(void *, s32, s32);
extern void Fx_SpawnSparkBurst(void *, s32, s32, s32, s32);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void Math_ReflectVector(s32 *, s32 *, s32 *);

void Proj_DefaultImpact(void *arg0, void *arg1, void *arg2) {
    s32 dir[3];
    s32 normal[3];
    s32 reflected[3];

    dir[0] = *(s32 *)((u8 *)arg2 + 0) - *(s32 *)((u8 *)arg1 + 0x14);
    dir[1] = *(s32 *)((u8 *)arg2 + 4) - *(s32 *)((u8 *)arg1 + 0x18);
    dir[2] = *(s32 *)((u8 *)arg2 + 8) - *(s32 *)((u8 *)arg1 + 0x1C);
    Math_NormalizeVector(dir, dir);
    normal[0] = *(s32 *)((u8 *)arg0 + 0x44);
    normal[1] = *(s32 *)((u8 *)arg0 + 0x48);
    normal[2] = *(s32 *)((u8 *)arg0 + 0x4C);
    Math_NormalizeVector(normal, normal);
    Math_ReflectVector(dir, normal, reflected);
    if (*(u8 *)((u8 *)arg0 + 1) != 0 && (*(s32 *)((u8 *)arg1 + 0xFC) & 0x04000000)) {
        Fx_SpawnSparkBurst(arg2, 0x10, 0, 0x808080, 0xF);
        Fx_SpawnExplosionAtPoint(arg2, 0, 0x808080);
        Asteroid_SpawnFragments(arg2, 1, 0x12C, 0x3C, 0x129);
    }
}
