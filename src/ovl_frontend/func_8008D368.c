/** Cheat_ResetInput @ 0x8008D368 (FRONTEND.OVL) [confirmed]
 * Resets the state of the cheat code recognizer (0x800AF638/640/644)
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

extern s32 D_800AF638;
extern s32 D_800AF640;
extern s32 D_800AF644;

void Cheat_ResetInput(void) {
    D_800AF638 = 0;
    D_800AF640 = 0;
    D_800AF644 = 0;
}
