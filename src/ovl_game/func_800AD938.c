#include "common.h"
/** Ai_OrderAttachBossMode0 @ 0x800AD938 (GAME.OVL) [confirmed]
 * Order 56: identical to 55 but Boss_Attach(obj,0); writes arg1 into +0x45 of the boss structure.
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

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
void *Boss_Attach(s32, M2C_UNK);                    /* extern */

void Ai_OrderAttachBossMode0(void *arg0) {
    s32 temp_s1;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, s32 *, 8);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        M2C_FIELD(Boss_Attach(M2C_FIELD(temp_s0, s32 *, 0x1C), 0), s8 *, 0x45) = (s8) temp_s1;
    }
}
