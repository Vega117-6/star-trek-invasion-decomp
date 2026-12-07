/** Ai_OrderFollowObject @ 0x800A6A9C (GAME.OVL) [confirmed]
 * Order 63: Ai_OrderMoveTo, then obj+0x48 = Ai_UpdateFollowObject.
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

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Ai_OrderMoveTo(void *);                     /* extern */
extern M2C_UNK Ai_UpdateFollowObject;

void Ai_OrderFollowObject(void *arg0) {
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s1) != 0) {
        Ai_OrderMoveTo(arg0);
        M2C_FIELD(M2C_FIELD(temp_s1, void **, 0x1C), M2C_UNK **, 0x48) = &Ai_UpdateFollowObject;
    }
}
