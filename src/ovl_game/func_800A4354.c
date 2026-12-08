#include "common.h"
/** Script_Cmd_SetCurrentGate @ 0x800A4354 (GAME.OVL) [confirmed]
 * Cmd: 1 arg (object): if Ai_IsOrderTargetAlive, calls Gate_SetCurrent(ship +0x1c), which makes the gate current
 * (docking rings); returns 1. 40 uses, all in MISS1 with 'Training Hoop2' inside the 'Docked Trigger' triggers.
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

s32 Ai_IsPlacedObjectAlive(void *);                 /* extern */
M2C_UNK Gate_SetCurrent(s32);                       /* extern */

s32 Script_Cmd_SetCurrentGate(s32 arg0, void **arg1) {
    void *temp_s0;

    temp_s0 = *arg1;
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        Gate_SetCurrent(M2C_FIELD(temp_s0, s32 *, 0x1C));
    }
    return 1;
}
