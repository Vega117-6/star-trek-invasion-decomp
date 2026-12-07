/** Databank_UpdateFadeColors @ 0x8007C138 (FRONTEND.OVL) [confirmed]
 * Read: scales the three colors 0x808080/0x605068/0x325A78 with Gfx_ScaleColor by 0x80093BF8*16 (cap 0xFFF) and
 * saves them to 0x80093BEC/F0/F4.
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

s32 Gfx_ScaleColor(M2C_UNK, s32);                   /* extern */
extern M2C_UNK Fx_DrawAttachedGlowPair;

void Databank_UpdateFadeColors(void) {
    s32 var_s0;

    var_s0 = M2C_FIELD(&Fx_DrawAttachedGlowPair, s32 *, 0x3C) * 0x10;
    if (var_s0 >= 0x1000) {
        var_s0 = 0xFFF;
    }
    M2C_FIELD(&Fx_DrawAttachedGlowPair, s32 *, 0x30) = Gfx_ScaleColor(0x808080, var_s0);
    M2C_FIELD(&Fx_DrawAttachedGlowPair, s32 *, 0x34) = Gfx_ScaleColor(0x605068, var_s0);
    M2C_FIELD(&Fx_DrawAttachedGlowPair, s32 *, 0x38) = Gfx_ScaleColor(0x325A78, var_s0);
}
