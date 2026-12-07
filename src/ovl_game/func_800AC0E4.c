/** Ai_OrderSetRadarShape @ 0x800AC0E4 (GAME.OVL) [confirmed]
 * Order 51: obj+0x167 = arg1; Radar_Draw (lines 110-116) compares it with 0 and 1 to choose the symbol
 * shape/size.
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

void Ai_OrderSetRadarShape(void *arg0) {
    s32 temp_s1;
    void *temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    temp_s1 = M2C_FIELD(arg0, s32 *, 8);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_a0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_a0, s8 *, 0x167) = (s8) temp_s1;
        Ai_FinishOrder(temp_a0);
    }
}
