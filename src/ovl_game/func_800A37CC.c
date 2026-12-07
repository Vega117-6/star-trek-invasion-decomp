/** Script_Cmd_EnableBossAttack @ 0x800A37CC (GAME.OVL) [confirmed]
 * Cmd 115, 0 args: 0x80121188 = 1; read by the IA routine 0x8011123c. 1 use (MISS6 MAIN).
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

extern s8 D_80121188;

s32 Script_Cmd_EnableBossAttack(void) {
    D_80121188 = 1;
    return 1;
}
