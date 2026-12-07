/** Borg_SpawnEscapeExplosion @ 0x80107F50 (GAME.OVL) [confirmed]
 * Only caller Borg_UpdateEscapeExplosions (80108550). Position = object(+0x14..) + 52500 (0xcd14) * third column
 * of matrix +0x10C (local Z axis: +0x110/+0x116/+0x11c) + Math_RandomSignedRange(5000,20000) * each component of
 * columns 0 and 1 (local X and Y): random point around a point 52500 units along the object's Z axis.
 * Fx_SpawnExplosionAt(0,pos,2) always; with probability 1/6 (Math_RandRange(0,5)==0) and bit0 of param_2 also
 * Fx_SpawnDebrisPieces(object,2,pos,7). Renamed: the Fx_ prefix and 'Near' do not say it belongs to the Borg
 * escape explosion and that the offset is fixed along Z; no other caller.
 */
#include "common.h"

typedef struct Vec3 { s32 x, y, z; } Vec3;
typedef struct Borg {
    u8 pad0[0x14];
    Vec3 pos;
    u8 pad20[0xEC];
    s16 m10C; s16 m10E; s16 m110; s16 m112; s16 m114; s16 m116; s16 m118; s16 m11A; s16 m11C;
} Borg;
extern s32 Math_RandomSignedRange(s32 lo, s32 hi);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Fx_SpawnExplosionAt(s32 a, Vec3 *pos, s32 kind, s32 z);
extern void Fx_SpawnDebrisPieces(Borg *borg, s32 kind, Vec3 *pos, s32 count);
void Borg_SpawnEscapeExplosion(Borg *borg, s32 flags) {
    Vec3 v;
    Vec3 w;
    s32 k = 0xCD14;
    w.x = borg->m110;
    w.y = borg->m116;
    w.z = borg->m11C;
    v.x = (Math_RandomSignedRange(5000, 20000) * borg->m10C) >> 12;
    v.y = (Math_RandomSignedRange(5000, 20000) * borg->m112) >> 12;
    v.z = (Math_RandomSignedRange(5000, 20000) * borg->m118) >> 12;
    v.x += (Math_RandomSignedRange(5000, 20000) * borg->m10E) >> 12;
    v.y += (Math_RandomSignedRange(5000, 20000) * borg->m114) >> 12;
    v.z += (Math_RandomSignedRange(5000, 20000) * borg->m11A) >> 12;
    v.x += (w.x * k) >> 12;
    v.y += (w.y * k) >> 12;
    v.z += (w.z * k) >> 12;
    v.x += borg->pos.x;
    v.y += borg->pos.y;
    v.z += borg->pos.z;
    Fx_SpawnExplosionAt(0, &v, 2, v.z);
    if (Math_RandRange(0, 5) == 0 && (flags & 1)) {
        Fx_SpawnDebrisPieces(borg, 2, &v, 7);
    }
}
