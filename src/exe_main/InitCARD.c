/** InitCARD @ 0x80043920 (SLUS_009.24) [confirmed]
 * ChangeClearPAD(0), EnterCriticalSection, InitCARD2(pad_enable), kernel patch, ExitCriticalSection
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
M2C_UNK InitCARD2(s32);                             /* extern */
M2C_UNK Lib_CardCopyPatch();                        /* extern */
s32 Lib_CardGetPadFlag();                           /* extern */
M2C_UNK Lib_CardPatchKernel();                      /* extern */
M2C_UNK Lib_CardPatchKernel2();                     /* extern */

void InitCARD(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    ChangeClearPAD(0);
    EnterCriticalSection();
    if (Lib_CardGetPadFlag() == 0) {
        var_s0 = 0;
    }
    InitCARD2(var_s0);
    Lib_CardCopyPatch();
    Lib_CardPatchKernel();
    Lib_CardPatchKernel2();
    ExitCriticalSection();
}
