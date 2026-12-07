/** StopPAD @ 0x80043B6C (SLUS_009.24) [guessed]
 * Lib_PadKernelJump2, StopPAD2, Lib_IntRP1Remove, 0x8004FB30=0: libapi wrapper of StopPAD.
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

M2C_UNK Lib_IntRP1Remove();                         /* extern */
M2C_UNK Lib_PadKernelJump2();                       /* extern */
M2C_UNK StopPAD2();                                 /* extern */
extern s32 D_8004FB30;

void StopPAD(void) {
    Lib_PadKernelJump2();
    StopPAD2();
    Lib_IntRP1Remove();
    D_8004FB30 = 0;
}
