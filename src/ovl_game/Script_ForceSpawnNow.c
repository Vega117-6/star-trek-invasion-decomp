#include "common.h"
/** Script_ForceSpawnNow @ 0x800A4D90 (GAME.OVL) [confirmed]
 * Callback: if Ai_IsOrderTargetAlive is false calls Mission_ActivateObject(object); then if the ship has
 * +0xfc&0x400000 (arrival from warp) calls Ship_EndWarpIn, which in turn raises the ShipReached event.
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

s32 Ai_IsPlacedObjectAlive();                       /* extern */
M2C_UNK Mission_ActivateObject(void *);             /* extern */
M2C_UNK Ship_EndWarpIn(void *);                     /* extern */

s32 Script_ForceSpawnNow(void *arg0) {
    void *temp_a0;

    if (Ai_IsPlacedObjectAlive() == 0) {
        Mission_ActivateObject(arg0);
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x1C);
    if (M2C_FIELD(temp_a0, s32 *, 0xFC) & 0x400000) {
        Ship_EndWarpIn(temp_a0);
    }
    return 1;
}
