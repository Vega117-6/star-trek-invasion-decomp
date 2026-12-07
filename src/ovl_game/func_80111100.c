/** Carrier_UpdateGlow @ 0x80111100 (GAME.OVL) [confirmed]
 * If the ship is alive (+0xC) brings ext+0x18..+0x22 to 4000 when the first value of part0's structure (+0x144
 * -> +0x14) has bit 1 or the second value is >= 51, to 0 when bit 2 or second value < 50 (hysteresis, unchanged
 * at 50); color levels, not shields (F039); called by Carrier_Update.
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

void Carrier_UpdateGlow(void *arg0) {
    s32 temp_a1;
    s32 temp_v1_2;
    void *temp_v1;

    if (M2C_FIELD(arg0, s8 *, 0xC) != 0) {
        temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x144), void **, 0x14);
        temp_a1 = M2C_FIELD(temp_v1, s32 *, 0);
        if ((temp_a1 & 1) || (temp_v1_2 = M2C_FIELD(temp_v1, s32 *, 4), ((temp_v1_2 < 0x33) == 0))) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x18) = 0xFA0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1A) = 0xFA0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1C) = 0xFA0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1E) = 0xFA0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x20) = 0xFA0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x22) = 0xFA0;
            return;
        }
        if ((temp_a1 & 2) || (temp_v1_2 < 0x32)) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x18) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1A) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1C) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x1E) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x20) = 0;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0), s16 *, 0x22) = 0;
        }
    }
}
