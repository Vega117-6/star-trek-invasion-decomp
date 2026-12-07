/** Weapon_StartEntityDetonation @ 0x800B039C (GAME.OVL) [confirmed]
 * Disassembled (absent from the index): if +0x166 < 2 sets it to 2 (detonation state), +0x58=0x2300, +0x5c=100,
 * clears +0xb8 and +0xd8; installed in +0x50 by Weapon_InitMineEntity and read by Weapon_DrawMineEntity
 * (+0x166==2 = glow).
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

void Weapon_StartEntityDetonation(void *arg0) {
    if ((u8) M2C_FIELD(arg0, u8 *, 0x166) < 2U) {
        M2C_FIELD(arg0, u8 *, 0x166) = 2U;
        M2C_FIELD(arg0, s32 *, 0x58) = 0x2300;
        M2C_FIELD(arg0, s32 *, 0xB8) = 0;
        M2C_FIELD(arg0, s32 *, 0x5C) = 0x64;
        M2C_FIELD(arg0, s32 *, 0xD8) = 0;
    }
}
