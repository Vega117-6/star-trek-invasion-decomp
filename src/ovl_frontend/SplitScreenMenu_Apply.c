#include "common.h"
/** SplitScreenMenu_Apply @ 0x800801C8 (FRONTEND.OVL) [confirmed]
 * Read: entry 0xF5 -> option +0x1C = 0, otherwise 1 (0x8005BD64); in GAME it changes the screen split for 2
 * players.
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

void SplitScreenMenu_Apply(void *arg0, void *arg1) {
    if (M2C_FIELD(arg1, s16 *, 0x10) == 0xF5) {
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x1C) = 0;
        return;
    }
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0x1C) = 1;
}
