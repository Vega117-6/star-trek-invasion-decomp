/** Script_RaiseShipReached @ 0x800AD32C (GAME.OVL) [confirmed]
 * (ship, point record): if the record has no ship or is active, raises event 4 (ShipReached, docs/missions.md
 * 3.3) on node *record with one argument = arrived ship. Callers: Ai_FollowPath, Ai_UpdateFollowPathOrder,
 * Ai_UpdateMoveTo, Ship_EndWarpIn.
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

M2C_UNK Script_RaiseEvent(s32, M2C_UNK, M2C_UNK, s32 *, s32); /* extern */

void Script_RaiseShipReached(s32 arg0, void *arg1) {
    s32 sp18;
    void *temp_v0;

    temp_v0 = M2C_FIELD(arg1, void **, 0x1C);
    if ((temp_v0 == NULL) || (M2C_FIELD(temp_v0, s8 *, 0xC) != 0)) {
        sp18 = arg0;
        Script_RaiseEvent(M2C_FIELD(arg1, s32 *, 0), 0xFF, 4, &sp18, 1);
    }
}
