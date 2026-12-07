/** Lib_PadEndFrame @ 0x8004D714 (SLUS_009.24) [confirmed]
 * Read: increments +0x4C and, depending on +0x46, zeroes the user buffer (0xFF,0) if the pad does not respond;
 * called by Lib_PadOnTransferDone.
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

extern M2C_UNK (*D_8005638C)(void *);

void Lib_PadEndFrame(void *arg0) {
    u32 temp_v1;
    u32 temp_v1_2;



    temp_v1 = M2C_FIELD(arg0, u8 *, 0x46);
    M2C_FIELD(arg0, s32 *, 0x4C) = (s32) (M2C_FIELD(arg0, s32 *, 0x4C) + 1);
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x4A);

            if (temp_v1_2 >= 2U) {
                M2C_FIELD(arg0, u8 *, 0x49) = 2U;
                M2C_FIELD(arg0, u8 *, 0x46) = 0xFFU;
                return;
            }
            goto block_5;
        }
        temp_v1_2 = M2C_FIELD(arg0, u8 *, 0x4A);

        if (temp_v1_2 < 4U) {
block_5:
            M2C_FIELD(arg0, u8 *, 0x4A) = temp_v1_2 + 1;
            return;
        }
        if (M2C_FIELD(arg0, u8 *, 0x49) != 0) {
            D_8005638C(arg0);
        }
        goto block_8;
    }
block_8:
    if (*M2C_FIELD(arg0, u8 **, 0x3C) != 0xF3) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), u8 *, 0) = 0xFF;
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s8 *, 1) = 0;
        M2C_FIELD(arg0, s8 *, 0xE8) = 0;
    }
}
