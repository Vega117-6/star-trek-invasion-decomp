/** Script_Cmd_StopVoice @ 0x800A4634 (GAME.OVL) [confirmed]
 * Native command 105 (0 args): Voice_Stop(1,1).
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

M2C_UNK Voice_Stop(M2C_UNK, M2C_UNK);               /* extern */

s32 Script_Cmd_StopVoice(void) {
    Voice_Stop(1, 1);
    return 1;
}
