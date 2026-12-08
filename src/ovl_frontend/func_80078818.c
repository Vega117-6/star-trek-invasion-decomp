#include "common.h"
/** Widget_AddHighlight @ 0x80078818 (FRONTEND.OVL) [confirmed]
 * Read: Widget_AllocGfx, sets depth 16000 on the widget, position and size in the child tween,
 * WidgetAnim_HighlightClip; frame/highlight used by dozens of menu inits.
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

void *Widget_AllocGfx();                            /* extern */
extern M2C_UNK WidgetAnim_HighlightClip;

void Widget_AddHighlight(s32 arg0, void *arg1) {
    s32 temp_v1;
    s32 temp_v1_2;
    void *temp_a0;
    void *temp_v0;

    temp_v0 = Widget_AllocGfx();
    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), void **, 0x18) = temp_v0;
    M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), s16 *, 6) = 0x3E80;
    temp_a0 = M2C_FIELD(temp_v0, void **, 0x10);
    M2C_FIELD(temp_a0, s32 *, 0x18) = 0;
    temp_v1 = M2C_FIELD(arg1, s16 *, 4) << 0x10;
    M2C_FIELD(temp_a0, s32 *, 4) = temp_v1;
    M2C_FIELD(temp_a0, s32 *, 0) = temp_v1;
    temp_v1_2 = M2C_FIELD(arg1, s16 *, 6) << 0x10;
    M2C_FIELD(temp_a0, s32 *, 0x10) = temp_v1_2;
    M2C_FIELD(temp_a0, s32 *, 0xC) = temp_v1_2;
    M2C_FIELD(temp_a0, u16 *, 0x1C) = (u16) M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), u16 *, 0x1C);
    M2C_FIELD(temp_a0, u16 *, 0x1E) = (u16) M2C_FIELD(M2C_FIELD(arg1, void **, 0xC), u16 *, 0x1E);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x14) = &WidgetAnim_HighlightClip;
}
