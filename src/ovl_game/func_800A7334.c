/** Ai_OrderStopMotion @ 0x800A7334 (GAME.OVL) [confirmed]
 * Handler for type 7: if obj+0xFC&0x800 (free motion) installs Ai_UpdateStopMotion, otherwise Ai_FinishOrder.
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
extern M2C_UNK Ai_UpdateStopMotion;

void Ai_OrderStopMotion(void *arg0) {
    void *temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, void **, 0x1C);
        if (M2C_FIELD(temp_a0, s32 *, 0xFC) & 0x800) {
            M2C_FIELD(temp_a0, M2C_UNK **, 0x48) = &Ai_UpdateStopMotion;
            return;
        }
        Ai_FinishOrder(temp_a0);
    }
}
