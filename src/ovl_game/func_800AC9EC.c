#include "common.h"
/** Ai_DrawWanderAndPulse @ 0x800AC9EC (GAME.OVL) [confirmed]
 * Draw of order 54: if obj+0x60 == 3 (rest) and frame DAT_800569BC&3 != 0 sets DAT_80056964 = 0xFFFFFF (white)
 * and Obj_DrawModel; then resets it to 0.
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

M2C_UNK Obj_DrawModel();                            /* extern */
extern s32 D_80056964;
extern s32 g_FrameCounter;

void Ai_DrawWanderAndPulse(void *arg0) {
    if ((M2C_FIELD(arg0, s32 *, 0x60) == 3) && (g_FrameCounter & 3)) {
        D_80056964 = 0xFFFFFF;
    }
    Obj_DrawModel();
    D_80056964 = 0;
}
