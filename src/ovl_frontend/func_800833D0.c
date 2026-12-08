#include "common.h"
/** PadConfig_Close @ 0x800833D0 (FRONTEND.OVL) [confirmed]
 * Read: closes the PadConfig screen (Screen_PadConfig_Handler): sets the exit animations of the pad widgets
 * according to the bits of param_3.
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

void PadConfig_Close(void *arg0, void *arg1, s32 arg2) {
    s32 temp_t1;
    s32 var_a3;
    s32 var_t0;
    void *temp_a0;
    void *temp_a3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *var_v1;

    temp_t1 = M2C_FIELD(arg1, s16 *, 0x10);
    if (arg2 & 4) {
        temp_a3 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x73C), void **, 0x10);
        M2C_FIELD(temp_a3, s32 *, 0x18) = 8;
        M2C_FIELD(temp_a3, s32 *, 4) = ((-M2C_FIELD(temp_a3, s16 *, 0x1C)) << 16);
        temp_v0 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x83C), void **, 0x10);
        M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0, s32 *, 0x18) = 0;
        M2C_FIELD(temp_v0, s32 *, 4) = 0xC00000;
        temp_v0_2 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x84C), void **, 0x10);
        M2C_FIELD(temp_v0_2, s32 *, 0x1C) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0x18) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 4) = 0xC00000;
        var_t0 = 8;
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 3);
    } else {
        var_t0 = 0;
    }
    if (arg2 & 2) {
        var_a3 = 0x70;
        if (temp_t1 & 4) {
            var_a3 = 0x71; temp_a3 = 0;
        }
        temp_a3 = M2C_FIELD(M2C_FIELD(((var_a3 * 0x10) + M2C_FIELD(arg0, void **, 4)), void **, 0xC), void **, 0x10);
        M2C_FIELD(temp_a3, s32 *, 0x18) = var_t0;
        M2C_FIELD(temp_a3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_a3, s16 *, 0x1E) << 0x10);
        temp_a3 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x72C), void **, 0x10);
        M2C_FIELD(temp_a3, s32 *, 0x18) = var_t0;
        M2C_FIELD(temp_a3, s32 *, 0x10) = (s32) (M2C_FIELD(temp_a3, s16 *, 0x1E) << 0x10);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 2);
    }
    if (arg2 & 1) {
        temp_a3 = M2C_FIELD(M2C_FIELD((((temp_t1 & 3) * 0x10) + M2C_FIELD(arg0, void **, 4)), void **, 0x74C), void **, 0x10);
        M2C_FIELD(temp_a3, s32 *, 4) = ((-M2C_FIELD(temp_a3, s16 *, 0x1C)) << 16);
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
    }
    temp_v0_3 = M2C_FIELD(arg0, void **, 4);
    var_v1 = temp_v0_3 + 0x7F0;
    temp_a0 = temp_v0_3 + 0x830;
    if (var_v1 != temp_a0) {
        do {
            temp_v0_4 = M2C_FIELD(M2C_FIELD(var_v1, void **, 0xC), void **, 0x10);
            var_v1 += 0x10;
            M2C_FIELD(temp_v0_4, s32 *, 0x18) = 0;
            M2C_FIELD(temp_v0_4, s32 *, 4) = 0;
        } while (var_v1 != temp_a0);
    }
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 4);
}
