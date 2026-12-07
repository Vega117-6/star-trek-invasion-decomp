/** Lib_PadCmd43 @ 0x8004C67C (SLUS_009.24) [confirmed]
 * Read: writes 0x43 to +0x36, parameter pointer +0x2C, parameter in +0x24, length 1; DualShock configuration
 * enter/exit command.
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

void Lib_PadCmd43(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x36) = 0x43;
    M2C_FIELD(arg0, void **, 0x2C) = (void *) (arg0 + 0x24);
    M2C_FIELD(arg0, s8 *, 0x24) = arg1;
    M2C_FIELD(arg0, s8 *, 0x35) = 1;
}
