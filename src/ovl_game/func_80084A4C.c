/** Ai_GetAvoidRadius @ 0x80084A4C (GAME.OVL) [confirmed]
 * Avoidance radius: for small ships the other's radius obj+0xF8 (+10000 if max turn tipo+0x18 < 0x7D1), for
 * capitals 4*own obj+0xF8. Callers Ai_FindObstacle and Ship_CollectNearbyWithDistance.
 */
#include "common.h"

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

extern s32 g_ShipTypes;

s32 Ai_GetAvoidRadius(void *arg0, void *arg1) {
    s32 temp_a1;
    s32 var_v0;

    if (M2C_FIELD(arg0, s32 *, 0xFC) & 0x100000) {
        return M2C_FIELD(arg0, s32 *, 0xF8) * 4;
    }
    temp_a1 = M2C_FIELD(arg1, s32 *, 0xF8);
    var_v0 = temp_a1;
    if (M2C_FIELD(((M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0xC8) * 0x44) + g_ShipTypes), s16 *, 0x18) < 0x7D1) {
        var_v0 = temp_a1 + 0x2710;
    }
    return var_v0;
}
