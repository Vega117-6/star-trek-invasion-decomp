/** Ship_LocalXZToWorldTrackNearest @ 0x80083344 (GAME.OVL) [confirmed]
 * Read: local point (x,0,z) rotated with +0x10c and + pos +0x14 into param_2; if param_7 is not null updates the
 * minimum distance (*param_7) from param_6 and the short id (*param_8) if better: used to choose the nearest
 * orbit point.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
extern void ApplyMatrixLV(void *matrix, void *in, void *out);
extern void Vec3_AddInPlace(void *vec, void *offset);
extern s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz, s32 ref);

void Ship_LocalXZToWorldTrackNearest(u8 *ship, VECTOR *vec, s32 x, s32 z, u16 index, VECTOR *origin, s32 *bestDist, u16 *bestIndex) {
    s32 dist;

    vec->vx = x;
    vec->vy = 0;
    vec->vz = z;
    ApplyMatrixLV(ship + 0x10C, vec, vec);
    Vec3_AddInPlace(vec, ship + 0x14);
    if (bestDist != NULL) {
        dist = Math_ApproxDistance3(vec->vx - origin->vx, vec->vy - origin->vy, vec->vz - origin->vz, vec->vx);
        if (*bestIndex == 0xFFFF || dist < *bestDist) {
            *bestDist = dist;
            *bestIndex = index;
        }
    }
}
