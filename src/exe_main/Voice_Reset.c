/** Voice_Reset @ 0x80033FD0 (SLUS_009.24) [confirmed]
 * Read: zeroes the voice queue counters (0x8006661C..28). Called from Game_Main and Voice_Stop.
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

extern s32 D_8006661C;
extern s16 D_80066620;
extern s16 D_80066622;
extern s16 D_80066624;
extern s16 D_80066626;
extern s16 D_80066628;

void Voice_Reset(void) {
    D_80066620 = 0;
    D_80066622 = 0;
    D_80066624 = 0;
    D_80066626 = 0;
    D_8006661C = 0;
    D_80066628 = 0;
}
