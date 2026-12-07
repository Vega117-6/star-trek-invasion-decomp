/** Briefing_ResetSecretCodes @ 0x8008D668 (FRONTEND.OVL) [confirmed]
 * Read: resets 0x800AF628/0x800AF62C (indices of the two secret sequences); called from MissionSelect_Open.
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

extern s32 D_800AF628;
extern s32 D_800AF62C;

void Briefing_ResetSecretCodes(void) {
    D_800AF628 = 0;
    D_800AF62C = 0;
}
