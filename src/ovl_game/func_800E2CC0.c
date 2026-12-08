#include "common.h"
/** Tractor_Release @ 0x800E2CC0 (GAME.OVL) [confirmed]
 * Closes object +0x10 of the structure, clears 0x1000 from +0xfc of object +0x18, restores +0x40 from +0x30, if
 * alive posts event 0x1b with Script_RaiseEventWithPair, zeroes +0x18 and sets state +0x60=2.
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

M2C_UNK Script_RaiseEventWithPair(s32, s32, M2C_UNK); /* extern */

void Tractor_Release(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_a0_2;
    void *temp_a0;
    void *temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_a0 = M2C_FIELD(arg2, void **, 0x10);
    if (temp_a0 != NULL) {
        M2C_FIELD(temp_a0, M2C_UNK (**)(void *), 0x4C)(temp_a0);
        M2C_FIELD(arg2, void **, 0x10) = NULL;
    }
    temp_v1 = M2C_FIELD(arg2, void **, 0x18);
    if ((temp_v1 != NULL) && (M2C_FIELD(temp_v1, s8 *, 0xC) != 0)) {
        temp_a0_2 = M2C_FIELD(temp_v1, s32 *, 0xFC);
        if (temp_a0_2 & 0x1000) {
            M2C_FIELD(temp_v1, s32 *, 0xFC) = (s32) (temp_a0_2 & ~0x1000);
            temp_v1_2 = M2C_FIELD(arg2, void **, 0x18);
            if (!(M2C_FIELD(temp_v1_2, s32 *, 0xFC) & 0x10)) {
                M2C_FIELD(temp_v1_2, s32 *, 0x40) = (s32) M2C_FIELD(arg2, s32 *, 0x30);
            }
            if (M2C_FIELD(M2C_FIELD(arg2, void **, 0x18), s32 *, 0x3C) > 0) {
                temp_v1_3 = M2C_FIELD(M2C_FIELD(arg2, void **, 0x18), void **, 0);
                if (temp_v1_3 != NULL) {
                    Script_RaiseEventWithPair(M2C_FIELD(temp_v1_3, s32 *, 0x50), M2C_FIELD(*M2C_FIELD(arg2, void ***, 4), s32 *, 0x50), 0x1B);
                }
            }
        }
    }
    M2C_FIELD(arg2, void **, 0x18) = NULL;
    M2C_FIELD(arg2, s16 *, 0x60) = 2;
}
