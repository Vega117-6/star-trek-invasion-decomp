#include "common.h"
/** Ai_FinishOrderIfQueued @ 0x800A15CC (GAME.OVL) [confirmed]
 * Called by Script_Cmd_SkipOrder (command 76, game_b_r2.md): if alive and ext+0x70 != 0, Ai_FinishOrder (skips
 * the current order).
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

M2C_UNK Ai_FinishOrder(void **);                    /* extern */
s32 Ai_IsPlacedObjectAlive();                       /* extern */

s32 Ai_FinishOrderIfQueued(void *arg0) {
    void **temp_a0;

    if (Ai_IsPlacedObjectAlive() != 0) {
        temp_a0 = M2C_FIELD(arg0, void ***, 0x1C);
        if (M2C_FIELD(*temp_a0, s16 *, 0x70) != 0) {
            Ai_FinishOrder(temp_a0);
        }
    }
    return 1;
}
