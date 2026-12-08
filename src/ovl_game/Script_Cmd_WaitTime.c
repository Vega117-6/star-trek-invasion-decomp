#include "common.h"
/** Script_Cmd_WaitTime @ 0x8009F858 (GAME.OVL) [confirmed]
 * Native command 3 (1 arg): thread+0xc = mission time 0x80116148 + arg and returns 0 (suspends).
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

extern s32 D_80116148;
extern void *D_8011D578;

s32 Script_Cmd_WaitTime(s32 arg0, s32 *arg1) {
    M2C_FIELD(D_8011D578, s32 *, 0xC) = (s32) (D_80116148 + *arg1);
    return 0;
}
