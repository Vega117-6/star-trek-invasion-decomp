/** Script_Cmd_PlayStockVoice @ 0x800A4F74 (GAME.OVL) [guessed]
 * Arg 1 -> Voice_Queue(0x12), arg 2 -> Voice_Queue(0x8A), otherwise nothing: the mechanism is clear but the
 * content of the voices is not proven.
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

M2C_UNK Voice_Queue(M2C_UNK, s32);                  /* extern */

s32 Script_Cmd_PlayStockVoice(s32 arg0, s32 *arg1) {
    M2C_UNK var_a0;
    s32 temp_a1;

    temp_a1 = *arg1;
    var_a0 = 0x12;
    if ((temp_a1 == 1) || (var_a0 = 0x8A, (temp_a1 == 2))) {
        Voice_Queue(var_a0, temp_a1);
    }
    return 1;
}
