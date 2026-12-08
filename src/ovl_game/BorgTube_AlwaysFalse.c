#include "common.h"
/** BorgTube_AlwaysFalse @ 0x801037B8 (GAME.OVL) [confirmed]
 * Body that only returns 0; callers UpdateSphere and UpdateDrone, which ignore its result
 */

/* identical to Stub_FileRead (matched), with its names changed by decomp.wtf */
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

s32 BorgTube_AlwaysFalse(void) {
    return 0;
}
