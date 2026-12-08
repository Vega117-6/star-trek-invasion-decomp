#include "common.h"
/** Boss_UpdateBeamFlicker @ 0x80101FF4 (GAME.OVL) [confirmed]
 * If the beam radius is non-zero and timer data+0x38 >= threshold1: amplitude +0xD4=0x8000, random colors
 * RandRange(2,0xE) in +0xC8/+0xD0; beyond threshold2 Beam_Kill and returns 1; called in state 5 of Boss_Update.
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

M2C_UNK Beam_Kill(void *);                          /* extern */
s32 Math_RandRange(M2C_UNK, M2C_UNK);               /* extern */

s32 Boss_UpdateBeamFlicker(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 temp_v0_2;

    if (arg1 != NULL) {
        if ((s32) M2C_FIELD(arg0, u16 *, 0x38) >= arg2) {
            M2C_FIELD(arg1, s32 *, 0xD4) = 0x8000;
            temp_v0 = Math_RandRange(2, 0xE);
            M2C_FIELD(arg1, s32 *, 0xC8) = (s32) (((temp_v0 * 0x10) | temp_v0) << 8);
            temp_v0_2 = Math_RandRange(6, 0xE);
            M2C_FIELD(arg1, s32 *, 0xD0) = (s32) ((temp_v0_2 * 0x10) | temp_v0_2);
            if ((s32) M2C_FIELD(arg0, u16 *, 0x38) >= arg3) {
                Beam_Kill(arg1);
                return 1;
            }
        }
        /* Duplicate return node #5. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
