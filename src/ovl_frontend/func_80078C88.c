#include "common.h"
/** WidgetAnim_PositionBrightness @ 0x80078C88 (FRONTEND.OVL) [confirmed]
 * Tween_ApplyPosition on the tween and Tween_ApplyBrightness on the second tween at +0x20, decrementing
 * desc+0x12 for each.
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

M2C_UNK Snd_Play(M2C_UNK, M2C_UNK);                 /* extern */
s32 Tween_ApplyBrightness(s32, void *);             /* extern */
s32 Tween_ApplyPosition(s32, void *);               /* extern */

void WidgetAnim_PositionBrightness(void *arg0, void *arg1, void *arg2) {
    s32 temp_s3;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg2, void **, 0x10);
    temp_s3 = M2C_FIELD(((M2C_FIELD(arg0, s32 *, 0x4C) * 4) + arg2), s32 *, 8);
    if (Tween_ApplyPosition(temp_s3, temp_s1) == 1) {
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) - 1);
    } else if ((M2C_FIELD(arg2, u16 *, 4) & 1) && (M2C_FIELD(temp_s1, s32 *, 0x18) == 0)) {
        Snd_Play(0xD5, 0xF);
        M2C_FIELD(arg2, u16 *, 4) = (u16) (M2C_FIELD(arg2, u16 *, 4) & 0xFFFE);
    }
    if (Tween_ApplyBrightness(temp_s3, temp_s1 + 0x20) == 1) {
        M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) - 1);
    }
}
