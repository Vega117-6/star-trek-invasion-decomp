#include "common.h"
/** Script_DetachShip @ 0x800A1E3C (GAME.OVL) [confirmed]
 * If the ship is alive (Ai_IsOrderTargetAlive) calls Obj_Detach(entity +0x1c); callback of command 26 and called
 * by Script_AttachShipTo 800a16f4 before reattaching.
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
M2C_UNK Obj_Detach(s32);                            /* extern */

s32 Script_DetachShip(void *arg0) {
    if (Ai_IsPlacedObjectAlive() != 0) {
        Obj_Detach(M2C_FIELD(arg0, s32 *, 0x1C));
    }
    return 1;
}
