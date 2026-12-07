/** Gfx_SetClearColor @ 0x8002A204 (SLUS_009.24) [confirmed]
 * Writes r,g,b into the r0,g0,b0 fields (+0x19..+0x1B) of both DRAWENVs 0x8005C378 and 0x8005C3F0: background
 * clear colour.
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

extern s8 D_8005C391;
extern s8 D_8005C392;
extern s8 D_8005C393;
extern s8 D_8005C409;
extern s8 D_8005C40A;
extern s8 D_8005C40B;

void Gfx_SetClearColor(s8 arg0, s8 arg1, s8 arg2) {
    D_8005C391 = arg0;
    D_8005C392 = arg1;
    D_8005C393 = arg2;
    D_8005C409 = arg0;
    D_8005C40A = arg1;
    D_8005C40B = arg2;
}
