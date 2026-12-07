/** Text_SetColor @ 0x80032250 (SLUS_009.24) [confirmed]
 * Builds RGB24 colour with code byte 0x64 (SPRT) if flag 0x80065FBC is 0, or 0x66 (semi-transparent SPRT)
 * otherwise, into 0x80065FB4. Many callers.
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

extern s32 D_80065FB4;
extern s16 D_80065FBC;

void Text_SetColor(s32 arg0) {
    s32 var_v0;
    s32 var_v1;

    if (D_80065FBC != 0) {
        var_v0 = arg0 & 0xFFFFFF;
        var_v1 = 0x66000000;
    } else {
        var_v0 = arg0 & 0xFFFFFF;
        var_v1 = 0x64000000;
    }
    D_80065FB4 = var_v0 | var_v1;
}
