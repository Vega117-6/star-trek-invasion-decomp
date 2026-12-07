/** Ship_ForceHidden @ 0x800ADDE4 (GAME.OVL) [confirmed]
 * Read: closes the effects, if not hidden saves +0x40 into +0x44, sets rest 80030514, flag +0xfc|=0x10 and
 * clears 0x400000; caller Script_SetShipHidden.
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

void *Obj_GetListHead(M2C_UNK);                     /* extern */
extern M2C_UNK Callback_Nop;

void Ship_ForceHidden(void *arg0) {
    M2C_UNK *temp_a0;
    void *var_s0;

    var_s0 = Obj_GetListHead(1);
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, s8 *, 0xC) != 0) && (M2C_FIELD(var_s0, s32 *, 0x100) & 0x20000) && ((u32) M2C_FIELD(var_s0, u32 *, 0x54) < 2U) && (M2C_FIELD(var_s0, s32 *, 0xD0) == arg0)) {
                M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x4C)(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x130);
        } while (var_s0 != NULL);
    }
    if (!(M2C_FIELD(arg0, s32 *, 0xFC) & 0x10)) {
        temp_a0 = M2C_FIELD(arg0, M2C_UNK **, 0x40);
        M2C_FIELD(arg0, M2C_UNK **, 0x40) = &Callback_Nop;
        M2C_FIELD(arg0, M2C_UNK **, 0x44) = temp_a0;
        M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) | 0x10);
    }
    M2C_FIELD(arg0, s32 *, 0xFC) = (s32) (M2C_FIELD(arg0, s32 *, 0xFC) & 0xFFBFFFFF);
}
