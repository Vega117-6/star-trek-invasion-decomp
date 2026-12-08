#include "common.h"
/** Cd_IncBcdPos @ 0x80040914 (SLUS_009.24) [confirmed]
 * Read: increments an MSF position in BCD (frame 0x74->0 with carry to seconds 0x59, minutes). Called from
 * Cd_ReadOnSector, Movie_DrvCallback, Snd_StreamOnSector.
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

void Cd_IncBcdPos(void *arg0) {
    s32 temp_a2;
    u8 temp_a1;
    u8 temp_a1_2;
    u8 temp_v1;
    u8 var_v0;

    temp_a1 = M2C_FIELD(arg0, u8 *, 2);
    if ((temp_a1 & 0xF) == 9) {
        M2C_FIELD(arg0, u8 *, 2) = (u8) (temp_a1 + 7);
        return;
    }
    if ((temp_a1 & 0xFF) != 0x74) {
        M2C_FIELD(arg0, u8 *, 2) = (u8) (temp_a1 + 1);
        return;
    }
    temp_a1_2 = M2C_FIELD(arg0, u8 *, 1);
    temp_a2 = temp_a1_2 & 0xF;
    M2C_FIELD(arg0, u8 *, 2) = 0U;
    if (temp_a2 != 9) {
        M2C_FIELD(arg0, u8 *, 1) = (u8) (temp_a1_2 + 1);
        return;
    }
    if ((temp_a1_2 & 0xFF) != 0x59) {
        M2C_FIELD(arg0, u8 *, 1) = (u8) (temp_a1_2 + 7);
        return;
    }
    temp_v1 = M2C_FIELD(arg0, u8 *, 0);
    M2C_FIELD(arg0, u8 *, 1) = 0U;
    if ((temp_v1 & 0xF) == temp_a2) {
        var_v0 = temp_v1 + 7;
    } else {
        var_v0 = temp_v1 + 1;
    }
    M2C_FIELD(arg0, u8 *, 0) = var_v0;
}
