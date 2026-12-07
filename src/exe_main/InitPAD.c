/** InitPAD @ 0x80043AAC (SLUS_009.24) [guessed]
 * Twin of 0x80043A1C that ends with InitPAD2(args) and 0x8004FB30=1: libapi wrapper of InitPAD.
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
M2C_UNK InitPAD2(s32, M2C_UNK, M2C_UNK, M2C_UNK);   /* extern */
M2C_UNK Lib_IntRP1Install();                        /* extern */
M2C_UNK Lib_PadPatchKernel();                       /* extern */
M2C_UNK Lib_PadPatchKernel2();                      /* extern */
extern s32 D_8004FB30;

void InitPAD(s32 arg0, M2C_UNK arg1, M2C_UNK arg2, M2C_UNK arg3) {
    Lib_PadPatchKernel2();
    EnterCriticalSection();
    Lib_PadPatchKernel();
    ExitCriticalSection();
    ChangeClearPAD(0);
    Lib_IntRP1Install();
    InitPAD2(arg0, arg1, arg2, arg3);
    D_8004FB30 = 1;
}
