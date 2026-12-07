/** SetVideoMode @ 0x80049000 (SLUS_009.24) [confirmed]
 * swaps the global 0x800511A0 read by SetDefDrawEnv; main calls it with 0 (NTSC)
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

extern s32 D_800511A0;

s32 SetVideoMode(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_800511A0;
    D_800511A0 = arg0;
    return temp_v0;
}
