#include "common.h"
/** Tween_FadeToDim @ 0x80079944 (FRONTEND.OVL) [confirmed]
 * Moves the value toward 0x300000 (brightness 0x30) with step +8 and sets target +4=0xF80000, copies into r,g,b;
 * callers WidgetAnim_Dim, DimOrHighlight, *Selectable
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

void Tween_FadeToDim(void *arg0, void *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    u32 temp_v0_3;

    temp_v1 = M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(arg1, s32 *, 4) = 0xF80000;
    if (temp_v1 <= 0x2FFFFF) {
        temp_v0 = temp_v1 + M2C_FIELD(arg1, s32 *, 8);
        M2C_FIELD(arg1, s32 *, 0) = temp_v0;
        if (temp_v0 > 0x300000) {
            M2C_FIELD(arg1, s32 *, 0) = 0x300000;
        }
    } else if (temp_v1 > 0x300000) {
        temp_v0_2 = temp_v1 - M2C_FIELD(arg1, s32 *, 8);
        M2C_FIELD(arg1, s32 *, 0) = temp_v0_2;
        if (temp_v0_2 <= 0x2FFFFF) {
            M2C_FIELD(arg1, s32 *, 0) = 0x300000;
        }
    }
    temp_v0_3 = (u32) (M2C_FIELD(arg1, s32 *, 0) + 0x3000) >> 0x10;
    M2C_FIELD(arg0, s8 *, 6) = (s8) temp_v0_3;
    M2C_FIELD(arg0, s8 *, 5) = (s8) temp_v0_3;
    M2C_FIELD(arg0, s8 *, 4) = (s8) temp_v0_3;
}
