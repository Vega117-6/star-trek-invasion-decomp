#include "common.h"
/** BorgTube_RemoveActiveElement @ 0x800D11DC (GAME.OVL) [confirmed]
 * Finds param_2 among the 15 slots tube+0x14..+0x3c, zeroes +0x38, Unlink, kills the beams +0x60/+0x64, zeroes
 * the slot and decrements tube+0x10; callers OnElementShipDestroyed, DestroyHazard, OnNodeShipDestroyed.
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

M2C_UNK Beam_Kill(s32 *);                           /* extern */
M2C_UNK BorgTube_UnlinkElement(void *, void *);     /* extern */

void BorgTube_RemoveActiveElement(void *arg0, void *arg1) {
    s32 *temp_a0;
    s32 temp_v1;
    void *var_s1;

    var_s1 = arg0;
    temp_v1 = var_s1 + 0x3C;
loop_1:
    if (M2C_FIELD(var_s1, s32 *, 0x14) == arg1) {
        M2C_FIELD(arg1, s32 *, 0x38) = 0;
        BorgTube_UnlinkElement(arg0, arg1);
        temp_a0 = M2C_FIELD(arg1, s32 **, 0x60);
        if ((temp_a0 != NULL) && (*temp_a0 != 0)) {
            Beam_Kill(temp_a0);
            M2C_FIELD(arg1, s32 **, 0x60) = NULL;
            Beam_Kill(M2C_FIELD(arg1, s32 **, 0x64));
            M2C_FIELD(arg1, s32 **, 0x64) = NULL;
        }
        M2C_FIELD(var_s1, s32 *, 0x14) = 0;
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (M2C_FIELD(arg0, s32 *, 0x10) - 1);
        return;
    }
    var_s1 += 4;
    if ((s32) var_s1 >= temp_v1) {
        return;
    }
    goto loop_1;
}
