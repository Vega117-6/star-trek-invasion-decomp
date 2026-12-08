#include "common.h"
/** BorgTube_TryFireAtPlayer @ 0x80102B48 (GAME.OVL) [confirmed]
 * Renamed: callers only BorgTube_UpdateSphere/Drone/Spinner; with probability tied to the value +0x58->+0x68->+8
 * (rand % (0x200 - v << param_4) < 0x100) and, if BorgTube_AnyListedNodeFlagged/Borg_RaycastNearestHit do not
 * obstruct, Turret_FireLeadShotAtPlayer (radius 150000).
 */

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 BorgTube_AnyNearbyNodeHasThirdExit(s32, s32);   /* extern */
s32 Borg_RaycastNearestHit(s32, s32, void *, M2C_UNK *); /* extern */
M2C_UNK Turret_FireLeadShotAtPlayer(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern s32 g_PlayerShips;
extern s32 g_RandomSeed;

void BorgTube_TryFireAtPlayer(void *arg0, M2C_UNK arg1, M2C_UNK arg2, s32 arg3) {
    M2C_UNK sp10[4];
    s32 temp_s0;
    s32 temp_v1;
    s32 var_a1;

    var_a1 = (0x200 - M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x58), void **, 0x68), s16 *, 8)) << arg3;
    if (var_a1 <= 0) {
        var_a1 = 1;
    }
    temp_v1 = ((s32) -g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
    g_RandomSeed = temp_v1;
    if ((((s32) (temp_v1 & 0x7FFFFFFF) % var_a1) < 0x100) && ((temp_s0 = M2C_FIELD(arg0, s32 *, 0x54), (BorgTube_AnyNearbyNodeHasThirdExit(temp_s0, var_a1) == 0)) || (Borg_RaycastNearestHit(temp_s0, g_PlayerShips + 0x14, arg0 + 0x14, sp10) == 0))) {
        Turret_FireLeadShotAtPlayer(arg0, arg1, arg2, 0x249F0);
    }
}
