#include "common.h"
/** Ship_FaceTowards @ 0x800B47FC (GAME.OVL) [confirmed]
 * Read: Math_LookAtMatrix(direction toward the other, up = -(+0x10e,+0x114,+0x11a)) writes matrix +0x10c; caller
 * Ai_OrderFaceObject.
 */

void Math_LookAtMatrix(s32 *eye, s32 *angles, void *matrix);

void Ship_FaceTowards(u8 *ship, u8 *target) {
    s32 delta[4];
    s32 angles[4];
    s32 *out;

    delta[0] = *(s32 *)(target + 0x14) - *(s32 *)(ship + 0x14);
    delta[1] = *(s32 *)(target + 0x18) - *(s32 *)(ship + 0x18);
    delta[2] = *(s32 *)(target + 0x1C) - *(s32 *)(ship + 0x1C);
    out = angles;
    out[0] = -*(s16 *)(ship + 0x10E);
    out[1] = -*(s16 *)(ship + 0x114);
    out[2] = -*(s16 *)(ship + 0x11A);
    Math_LookAtMatrix(delta, out, ship + 0x10C);
}
