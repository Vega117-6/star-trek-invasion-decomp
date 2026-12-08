#include "common.h"
/** Borg_SpawnRandomExplosionInXYPlane @ 0x80107E48 (GAME.OVL) [confirmed]
 * Point at a random distance in [-20000,20000] rotated by a random Z angle (RotMatrixYXZ) around the object,
 * Fx_SpawnExplosionAtPoint gray 0x808080; no direct caller (dead code or called via pointer).
 */

s32 ApplyMatrixLV(s16 *, s32 *, s32 *);
s32 Fx_SpawnExplosionAtPoint(s32 *, s32, s32);
s32 Math_RandRange(s32, s32);
s32 RotMatrixYXZ(s16 *, s16 *);

void Borg_SpawnRandomExplosionInXYPlane(void *arg0) {
    s16 matrix[16];
    s16 angles[3];
    s32 pos[3];

    angles[0] = 0;
    angles[1] = 0;
    angles[2] = Math_RandRange(0, 0x1000);
    RotMatrixYXZ(angles, matrix);
    pos[0] = Math_RandRange(-0x4E20, 0x4E20);
    pos[1] = 0;
    pos[2] = 0;
    ApplyMatrixLV(matrix, pos, pos);
    pos[0] += ((s32 *)arg0)[0x14 / 4];
    pos[1] += ((s32 *)arg0)[0x18 / 4];
    pos[2] += ((s32 *)arg0)[0x1C / 4];
    Fx_SpawnExplosionAtPoint(pos, 0, 0x808080);
}
