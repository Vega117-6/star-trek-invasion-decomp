#include "common.h"
/** Msg_Dismiss @ 0x80033990 (SLUS_009.24) [confirmed]
 * Param 0 -> Msg_Reset; otherwise if 0x800667EA!=0 sets the counter 0x800667E8 to 1 (expires the next frame).
 * Only caller: Script_Cmd_ClearMessages.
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

M2C_UNK Msg_Reset();                                /* extern */
extern s16 D_800667E8;
extern s16 D_800667EA;

void Msg_Dismiss(s32 arg0) {
    if (arg0 == 0) {
        Msg_Reset();
        return;
    }
    if (D_800667EA != 0) {
        D_800667E8 = 1;
    }
}
