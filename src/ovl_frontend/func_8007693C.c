#include "common.h"
/** Frontend_UpdatePads @ 0x8007693C (FRONTEND.OVL) [confirmed]
 * Read: Pad_Read and ctx+0x30 = type of pad 2 (0x80056B92) if 0x80056B90 != 0, otherwise 0 (second controller
 * present).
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

M2C_UNK Pad_Read();                                 /* extern */
extern s16 D_80056B90;
extern s16 D_80056B92;

void Frontend_UpdatePads(void *arg0) {
    Pad_Read();
    if (D_80056B90 == 0) {
        M2C_FIELD(arg0, s32 *, 0x30) = 0;
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_80056B92;
}
