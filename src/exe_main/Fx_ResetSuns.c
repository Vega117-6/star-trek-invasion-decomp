/** Fx_ResetSuns @ 0x80024C30 (SLUS_009.24) [confirmed]
 * zeroes the sun count 0x800569A4 (main RAM, not scratchpad); does not free memory (Fx_FreeSuns does); called
 * from Game_Main.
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

s32 D_800569A4;

void Fx_ResetSuns(void) {
    D_800569A4 = 0;
}
