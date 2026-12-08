#include "common.h"
/** Ai_OrderUseWaypointNav @ 0x800A6A44 (GAME.OVL) [confirmed]
 * Order 64: obj+0x104 |= 0x8000000 (Ai_UpdateMoveTo will use Ai_MoveToWaypoint instead of Ai_SteerTowards) and
 * Ai_FinishOrder.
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

M2C_UNK Ai_FinishOrder(void *);                     /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */

void Ai_OrderUseWaypointNav(void *arg0) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_v0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0x104) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x104) | 0x08000000);
        Ai_FinishOrder(M2C_FIELD(temp_s0, void **, 0x1C));
    }
}
