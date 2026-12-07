/** Script_Cmd_SetDustColor @ 0x800A3B74 (GAME.OVL) [confirmed]
 * Cmd 84, 1 arg: 0x80066ef8 = 0x52000000 + a0 (BGR colour, GPU command), 0 if a0=0; read by 0x8003b148 (dust);
 * cleared in Stars_InitDust. 16 uses in 16 DSMs.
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

extern s32 D_80066EF8;

s32 Script_Cmd_SetDustColor(s32 arg0, s32 *arg1) {
    s32 temp_a1;

    temp_a1 = *arg1;
    if (temp_a1 != 0) {
        D_80066EF8 = temp_a1 + 0x52000000;
    } else {
        D_80066EF8 = 0;
    }
    return 1;
}
