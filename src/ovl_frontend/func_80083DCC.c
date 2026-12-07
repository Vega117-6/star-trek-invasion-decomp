/** PadSelectMenu_InitPanelWidget @ 0x80083DCC (FRONTEND.OVL) [confirmed]
 * Read: Tween_InitGrow(10,0), Widget_SetAnchor(0,2), WidgetAnim_Size; init of the PadSelect screen panel widget.
 */
#include "common.h"

/* identical to DualBlastUnits_InitPanelWidget (matched), with its names changed by decomp.wtf */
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

M2C_UNK Tween_InitGrow(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Widget_SetAnchor(void *, s32, M2C_UNK, M2C_UNK); /* extern */
extern M2C_UNK WidgetAnim_Size;

void PadSelectMenu_InitPanelWidget(s32 arg0, void *arg1, void *arg2) {
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg2, void **, 0xC);
    Tween_InitGrow(temp_s0, M2C_FIELD(temp_s0, s32 *, 0x10), 0xA, 0);
    Widget_SetAnchor(arg2, M2C_FIELD(temp_s0, s32 *, 0x10), 0, 2);
    M2C_FIELD(temp_s0, M2C_UNK **, 0x14) = &WidgetAnim_Size;
    M2C_FIELD(temp_s0, u16 *, 4) = (u16) (M2C_FIELD(temp_s0, u16 *, 4) | 1);
    M2C_FIELD(arg1, u8 *, 0x12) = (u8) (M2C_FIELD(arg1, u8 *, 0x12) + 1);
}
