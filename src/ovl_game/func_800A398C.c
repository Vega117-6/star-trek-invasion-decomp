/** Script_Cmd_CreateGravityWell @ 0x800A398C (GAME.OVL) [confirmed]
 * Cmd 77, 2 args: Hazard_CreateGravityWell(a0 object, a1 strength/radius 200..300). Used only in the versus DSMs
 * (DEATH1/2/4). 7 uses in 3 DSMs.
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

M2C_UNK Hazard_CreateGravityWell(s32, s32);         /* extern */

s32 Script_Cmd_CreateGravityWell(s32 arg0, void *arg1) {
    Hazard_CreateGravityWell(M2C_FIELD(arg1, s32 *, 0), M2C_FIELD(arg1, s32 *, 4));
    return 1;
}
