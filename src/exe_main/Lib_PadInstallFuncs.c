/** Lib_PadInstallFuncs @ 0x8004D390 (SLUS_009.24) [confirmed]
 * Read: assigns Lib_PadPrepareCmd, Lib_PadIsBusy and Lib_PadParseResponse to 0x800563A0/A4/A8; only caller
 * PadInitDirect.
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

extern M2C_UNK *D_800563A0;
extern M2C_UNK *D_800563A4;
extern M2C_UNK *D_800563A8;
extern M2C_UNK Lib_PadIsBusy;
extern M2C_UNK Lib_PadParseResponse;
extern M2C_UNK Lib_PadPrepareCmd;

void Lib_PadInstallFuncs(void) {
    D_800563A0 = &Lib_PadPrepareCmd;
    D_800563A4 = &Lib_PadIsBusy;
    D_800563A8 = &Lib_PadParseResponse;
}
