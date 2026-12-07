/** PadSetActAlign @ 0x8004B000 (SLUS_009.24) [guessed]
 * called with (port, alignment table) after PadGetState==6.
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

M2C_UNK Lib_PadSetActAlign(s32, M2C_UNK);           /* extern */
extern s32 (*D_8005639C)();

void PadSetActAlign(s32 arg0, M2C_UNK arg1) {
    Lib_PadSetActAlign(D_8005639C(), arg1);
}
