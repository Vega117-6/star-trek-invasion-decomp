/** PAD_init @ 0x80043A1C (SLUS_009.24) [confirmed]
 * Read: Lib_PadPatchKernel2/Lib_PadPatchKernel, ChangeClearPAD(0), Lib_IntRP1Install, PAD_init2 with the same
 * arguments, flag 0x8004FB30=1; libapi PAD_init (capitalization as in the original).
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

M2C_UNK ChangeClearPAD(M2C_UNK);                    /* extern */
M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
M2C_UNK Lib_IntRP1Install();                        /* extern */
M2C_UNK Lib_PadPatchKernel();                       /* extern */
M2C_UNK Lib_PadPatchKernel2();                      /* extern */
M2C_UNK PAD_init2(s32, M2C_UNK, M2C_UNK, M2C_UNK);  /* extern */
extern s32 D_8004FB30;

void PAD_init(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    Lib_PadPatchKernel2();
    EnterCriticalSection();
    Lib_PadPatchKernel();
    ExitCriticalSection();
    ChangeClearPAD(0);
    Lib_IntRP1Install();
    PAD_init2(arg0, arg1, arg2, arg3);
    D_8004FB30 = 1;
}
