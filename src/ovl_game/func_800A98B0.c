/** Ai_UpdateFlyStraight @ 0x800A98B0 (GAME.OVL) [confirmed]
 * Counts obj+0x54 down to zero, then reduces ext+0x2C by obj+0x58 to 0, and advances obj+0x14..0x1C along the
 * local axis by ext+0x2C>>8. No turning.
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

void Ai_UpdateFlyStraight(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    void *temp_a0;
    void *temp_v1_2;

    temp_v0 = M2C_FIELD(arg0, s32 *, 0x54);
    if (temp_v0 != 0) {
        M2C_FIELD(arg0, s32 *, 0x54) = (s32) (temp_v0 - 1);
        goto block_5;
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0);
    temp_v1 = M2C_FIELD(temp_a0, s32 *, 0x2C);
    if (temp_v1 != 0) {
        M2C_FIELD(temp_a0, s32 *, 0x2C) = (s32) (temp_v1 - M2C_FIELD(arg0, s32 *, 0x58));
        temp_v1_2 = M2C_FIELD(arg0, void **, 0);
        if (M2C_FIELD(temp_v1_2, s32 *, 0x2C) < 0) {
            M2C_FIELD(temp_v1_2, s32 *, 0x2C) = 0;
        }
block_5:
        temp_v0_2 = M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C);
        if (temp_v0_2 != 0) {
            M2C_FIELD(arg0, s32 *, 0x14) = (s32) (M2C_FIELD(arg0, s32 *, 0x14) + ((s32) (M2C_FIELD(arg0, s16 *, 0x110) * (temp_v0_2 >> 8)) >> 0xC));
            M2C_FIELD(arg0, s32 *, 0x18) = (s32) (M2C_FIELD(arg0, s32 *, 0x18) + ((s32) (M2C_FIELD(arg0, s16 *, 0x116) * ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C) >> 8)) >> 0xC));
            M2C_FIELD(arg0, s32 *, 0x1C) = (s32) (M2C_FIELD(arg0, s32 *, 0x1C) + ((s32) (M2C_FIELD(arg0, s16 *, 0x11C) * ((s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0), s32 *, 0x2C) >> 8)) >> 0xC));
        }
    }
}
