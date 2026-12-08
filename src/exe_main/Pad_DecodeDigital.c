#include "common.h"
/** Pad_DecodeDigital @ 0x80038070 (SLUS_009.24) [confirmed]
 * Digital pad (type 4): buttons = ~halfword at buffer+2 (0x8006693A/0x80066962) masked 0xFFFF, zero if no button
 * is pressed.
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

s32 D_80056BA4;
s32 D_80056BA8;
s32 D_80056BC0;
s32 D_80056BC4;
extern M2C_UNK D_80066938;
extern u16 D_8006693A;
extern u16 D_80066962;

void Pad_DecodeDigital(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    if (arg0 == &D_80066938) {
        temp_v0 = ~D_8006693A & 0xFFFF;
        D_80056BC0 = temp_v0;
        if (temp_v0 == 0xFFFF) {
            D_80056BC0 = 0;
            D_80056BA4 = 0;
        }
    } else {
        temp_v0_2 = ~D_80066962 & 0xFFFF;
        D_80056BC4 = temp_v0_2;
        if (temp_v0_2 == 0xFFFF) {
            D_80056BC4 = 0;
            D_80056BA8 = 0;
        }
    }
}
