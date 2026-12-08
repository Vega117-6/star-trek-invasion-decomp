#include "common.h"
/** Ai_OrderIgnoreVortex @ 0x800AD134 (GAME.OVL) [confirmed]
 * Order 62: obj+0x100 |= 0x200000; Vortex_PullShips 800FC7EC (line 25) excludes ships with that bit.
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

void Ai_OrderIgnoreVortex(void *arg0) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = M2C_FIELD(arg0, void **, 4);
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_v0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0x100) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x100) | 0x200000);
        Ai_FinishOrder(M2C_FIELD(temp_s0, void **, 0x1C));
    }
}
