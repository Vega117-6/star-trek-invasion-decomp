#include "common.h"
/** VSyncCallback @ 0x800485B0 (SLUS_009.24) [confirmed]
 * Official libetc name VSyncCallback(f). Registers the callback at index 4 of the VBlank table (0x80051150)
 * through the setter at slot +0x14. Called by Cd_Init, Gfx_InitFrameQueue and Movie_Save/RestoreCallbacks.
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

extern void *D_80051120;

void VSyncCallback(s32 arg0) {
    M2C_FIELD(D_80051120, M2C_UNK (**)(M2C_UNK, s32), 0x14)(4, arg0);
}
