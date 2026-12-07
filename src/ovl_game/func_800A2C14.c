/** Script_SetShipLeash @ 0x800A2C14 (GAME.OVL) [confirmed]
 * Callback for cmd 52: AI +0x14c = anchor (a0=-1 -> 0), AI +0x148 = radius (a1); Ai_UpdateCombat (0x800bdfd4)
 * compares with Ship_GetDistanceInRadii and steers the ship back to the anchor (lines 120-141).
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

s32 Script_SetShipLeash(void *arg0, void *arg1) {
    s32 temp_a2;
    void **temp_v1;
    void *temp_a0;

    temp_v1 = M2C_FIELD(arg0, void ***, 0x1C);
    if (temp_v1 != NULL) {
        temp_a0 = *temp_v1;
        if (temp_a0 != NULL) {
            temp_a2 = M2C_FIELD(arg1, s32 *, 0);
            if (temp_a2 != -1) {
                M2C_FIELD(temp_a0, s32 *, 0x14C) = temp_a2;
            } else {
                M2C_FIELD(temp_a0, s32 *, 0x14C) = 0;
            }
            M2C_FIELD(*temp_v1, s16 *, 0x148) = (s16) M2C_FIELD(arg1, s32 *, 4);
        }
    }
    return 1;
}
