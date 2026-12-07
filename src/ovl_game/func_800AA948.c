/** Ai_OrderSetBeamDamage @ 0x800AA948 (GAME.OVL) [confirmed]
 * Order 29: ext+0xCA = arg1, passed twice (damage) to Beam_FireBetweenShips by Ai_FireBeamAtTarget and
 * Ai_UpdateBeamBarrage (read from the target ship in the second).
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

M2C_UNK Ai_FinishOrder(void **);                    /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */

void Ai_OrderSetBeamDamage(void *arg0) {
    s32 temp_s1;
    void **temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, s32 *, 8);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, void ***, 0x1C);
        M2C_FIELD(*temp_a0, s16 *, 0xCA) = (s16) temp_s1;
        Ai_FinishOrder(temp_a0);
    }
}
