/** Cd_Pause @ 0x8003FF84 (SLUS_009.24) [confirmed]
 * Read: Cd_AbortCurrent, then state 4 (suspended) on the head request. Called from Game_PauseMenu and from
 * saving.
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

M2C_UNK Cd_AbortCurrent();                          /* extern */
void *D_80056C48;

void Cd_Pause(void) {
    Cd_AbortCurrent();
    if (D_80056C48 != NULL) {
        M2C_FIELD(D_80056C48, s8 *, 9) = 4;
    }
}
