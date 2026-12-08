#include "common.h"
/** Widget_Unload @ 0x80078220 (FRONTEND.OVL) [confirmed]
 * Frees the primitives (Mem_Free) of the widget's graphics object and its child (+0x18), returns it to the pool
 * (0x8003C3BC) and clears bit 1 of the flags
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

M2C_UNK Mem_Free(s32);                              /* extern */
M2C_UNK Pool_Free(void *);                          /* extern */

void Widget_Unload(void *arg0) {
    void *temp_s0;
    void *temp_s0_2;

    temp_s0 = M2C_FIELD(M2C_FIELD(arg0, void **, 0xC), void **, 0x18);
    if (temp_s0 != NULL) {
        Mem_Free(M2C_FIELD(temp_s0, s32 *, 8));
        Pool_Free(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, void **, 0xC);
    Mem_Free(M2C_FIELD(temp_s0_2, s32 *, 8));
    Pool_Free(temp_s0_2);
    M2C_FIELD(arg0, u16 *, 0) = (u16) (M2C_FIELD(arg0, u16 *, 0) & 0xFFFE);
}
