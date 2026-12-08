#include "common.h"
/** Script_Cmd_SetVortexImmune @ 0x800A46C8 (GAME.OVL) [confirmed]
 * Cmd: 1 arg (object): if alive sets bit 0x40000 of +0x104; Vortex_PullShips 0x800fc7ec line 26 skips ships with
 * the bit. Ship_StartWarpJump and Ai_OrderWarpOut also set the same bit, and Ship_EndWarpIn clears it. 2 uses
 * MISS5 AsteroidsGravBombOff.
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

s32 Script_Cmd_SetVortexImmune(s32 arg0, void **arg1) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = *arg1;
    if (Ai_IsPlacedObjectAlive(temp_s0) != 0) {
        temp_v0 = M2C_FIELD(temp_s0, void **, 0x1C);
        M2C_FIELD(temp_v0, s32 *, 0x104) = (s32) (M2C_FIELD(temp_v0, s32 *, 0x104) | 0x40000);
    }
    return 1;
}
