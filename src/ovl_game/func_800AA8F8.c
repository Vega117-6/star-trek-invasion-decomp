#include "common.h"
/** Ai_OrderBlinkOnRadar @ 0x800AA8F8 (GAME.OVL) [confirmed]
 * Order 28: obj+0xFC |= 0x40000000; Radar_Draw 800A5288 (line 50) reads it to make the ship blink/show. Then
 * Ai_FinishOrder.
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

M2C_UNK Ai_FinishOrder(void *);                     /* extern */
s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */

void Ai_OrderBlinkOnRadar(void *arg0) {
    void *temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_a0, s32 *, 0xFC) = (s32) (M2C_FIELD(temp_a0, s32 *, 0xFC) | 0x40000000);
        Ai_FinishOrder(temp_a0);
    }
}
