#include "common.h"
/** Math_VectorLength @ 0x800E753C (GAME.OVL) [confirmed]
 * Normalizes the three components below 0x3FFF with a common shift, sum of squares, Math_Sqrt and reapplies the
 * shift: exact length; callers Beam_HitTestObjects, Fx_SpawnExplosionAt, Fx_SpawnShipExplosion,
 * NamedObj_UpdateSteam.
 */

s32 Math_Sqrt(s32);

s32 Math_VectorLength(s32 *arg0) {
    s32 comp[3];
    s32 mag;
    s32 shift;
    s32 absY;
    s32 absZ;

    mag = __builtin_abs(arg0[0]) | __builtin_abs(arg0[1]) | __builtin_abs(arg0[2]);
    shift = 0;
    if (mag >= 0x4000) {
        do {
            mag = mag >> 1;
            shift += 1;
        } while (mag >= 0x4000);
    }
    comp[0] = arg0[0] >> shift;
    comp[1] = arg0[1] >> shift;
    comp[2] = arg0[2] >> shift;
    return Math_Sqrt(comp[0] * comp[0] + comp[1] * comp[1] + comp[2] * comp[2]) << shift;
}
