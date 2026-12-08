#include "common.h"
/** Ai_CheckRollTarget @ 0x8007F8FC (GAME.OVL) [confirmed]
 * Compares ratan2(+0x112,+0x114) of the target with ext+0x13E; if it differs by more than 0x31 calls
 * Ai_StartRollMatch again. Sole caller Ai_UpdateRollManeuver.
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

M2C_UNK Ai_StartRollMatch(void **, void *);         /* extern */
s32 ratan2(s16, s16);                               /* extern */

void Ai_CheckRollTarget(void **arg0, void *arg1) {
    s32 var_v0;

    var_v0 = ratan2(M2C_FIELD(arg1, s16 *, 0x112), M2C_FIELD(arg1, s16 *, 0x114)) - M2C_FIELD(*arg0, s16 *, 0x13E);
    if (var_v0 < 0) {
        var_v0 = -var_v0;
    }
    if (var_v0 >= 0x32) {
        Ai_StartRollMatch(arg0, arg1);
    }
}
