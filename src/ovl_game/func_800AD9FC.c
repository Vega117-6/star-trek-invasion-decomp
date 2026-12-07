/** Ai_OrderHideHealthBars @ 0x800AD9FC (GAME.OVL) [confirmed]
 * Order 65: obj+0xFC |= 0x10000000; Hud_DrawTargetHealthBars 800F4FC8 (line 18) does not draw the health bars of
 * a ship with the bit set.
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

M2C_UNK Ai_FinishOrder(void *);                     /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */

void Ai_OrderHideHealthBars(void *arg0) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_v0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_v0, s32 *, 0xFC) | 0x10000000);
        Ai_FinishOrder(M2C_FIELD(temp_s0, void **, 0x1C));
    }
}
