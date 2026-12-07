/** Mission_ReadSection @ 0x80095740 (GAME.OVL) [confirmed]
 * Reads an 8-byte header: short count in *param_2, pointer = base + offset in *param_4, advances by 8.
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

void Mission_ReadSection(void **arg0, u16 *arg1, s32 arg2, s32 *arg3) {
    void *temp_v1;

    temp_v1 = *arg0;
    *arg1 = M2C_FIELD(temp_v1, u16 *, 0);
    *arg3 = arg2 + M2C_FIELD(temp_v1, s32 *, 4);
    *arg0 += 8;
}
