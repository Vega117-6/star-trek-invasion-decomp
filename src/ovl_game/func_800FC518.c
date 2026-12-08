#include "common.h"
/** Vortex_ApplyPull @ 0x800FC518 (GAME.OVL) [confirmed]
 * Adds to the velocity param_2 a tangential component (vx -= dy>>(s-1), vy += dx>>(s-1)) and, if the reduced
 * distance exceeds 10, a radial normalized <<4 >> s toward param_3 (+0x14); only caller Vortex_PullShips with s
 * = size class + 5.
 */

extern void Math_NormalizeVector(s32 *, s32 *, s32);
int abs(int);

void Vortex_ApplyPull(s32 *pos, s32 *vel, s32 *target, s32 shift) {
    s32 delta[3];
    s32 mag;
    s32 level;

    delta[0] = target[5] - pos[0];
    delta[1] = target[6] - pos[1];
    delta[2] = target[7] - pos[2];
    vel[0] -= delta[1] >> (shift - 1);
    vel[1] += delta[0] >> (shift - 1);

    /* abs() builtin: generates the abssi2 pattern with the move in the delay slot */
    mag = abs(delta[0]) | abs(delta[1]) | abs(delta[2]);
    level = 0;
    while (mag >= 0x4000) {
        mag = mag >> 1;
        level++;
    }
    delta[0] = delta[0] >> level;
    delta[1] = delta[1] >> level;
    delta[2] = delta[2] >> level;
    if (mag >= 0xB) {
        Math_NormalizeVector(delta, delta, level);
        vel[0] += (delta[0] * 0x10) >> shift;
        vel[1] += (delta[1] * 0x10) >> shift;
        vel[2] += (delta[2] * 0x10) >> shift;
    }
}
