/** Lib_PadModeCallback @ 0x8004C61C (SLUS_009.24) [confirmed]
 * Read: if +0x53==0 calls the callback 0x8005638C, otherwise +0x46=0xFE (or returns 1 if +0x46==2); callback of
 * PadSetMainMode.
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

extern M2C_UNK (*D_8005638C)();

s32 Lib_PadModeCallback(void *arg0) {
    if (M2C_FIELD(arg0, u8 *, 0x53) != 0) {
        if (M2C_FIELD(arg0, u8 *, 0x46) == 2) {
            return 1;
        }
        M2C_FIELD(arg0, u8 *, 0x46) = 0xFEU;
        goto block_5;
    }
    D_8005638C();
block_5:
    return 0;
}
