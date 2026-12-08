#include "common.h"
/** CdStatus @ 0x80044290 (SLUS_009.24) [guessed]
 * returns the byte 0x8004FBF4 (CD state; CdRead checks bits 0x10 shell open and 0xE0)
 */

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

extern u8 D_8004FBF4;

u8 CdStatus(void) {
    return D_8004FBF4;
}
