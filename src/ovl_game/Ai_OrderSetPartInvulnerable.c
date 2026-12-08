#include "common.h"
/** Ai_OrderSetPartInvulnerable @ 0x800AB220 (GAME.OVL) [confirmed]
 * Order 35: sets/clears bit arg1 of the mask ext+0xA0 (immunity per weapon type/part, ships.md §5.2).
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

M2C_UNK Ai_FinishOrder(void **, void **);           /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */

void Ai_OrderSetPartInvulnerable(void *arg0) {
    s32 temp_s0;
    s32 temp_s2;
    s32 temp_v1;
    void **temp_a1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 4);
    temp_s0 = M2C_FIELD(arg0, s32 *, 8);
    temp_s2 = M2C_FIELD(arg0, s32 *, 0xC);
    if (Ai_IsPlacedObjectAlive(temp_s1) != 0) {
        temp_a1 = M2C_FIELD(temp_s1, void ***, 0x1C);
        if (temp_s2 != 0) {
            temp_a0 = *temp_a1;
            M2C_FIELD(temp_a0, s32 *, 0xA0) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xA0) | (1 << temp_s0));
        } else {
            temp_a0_2 = *temp_a1;
            temp_v1 = M2C_FIELD(temp_a0_2, s32 *, 0xA0);
            if ((temp_v1 >> temp_s0) & 1) {
                M2C_FIELD(temp_a0_2, s32 *, 0xA0) = (s32) (temp_v1 ^ (1 << temp_s0));
            }
        }
        Ai_FinishOrder(temp_a1, temp_a1);
    }
}
