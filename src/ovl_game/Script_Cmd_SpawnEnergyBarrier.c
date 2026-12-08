#include "common.h"
/** Script_Cmd_SpawnEnergyBarrier @ 0x800A2110 (GAME.OVL) [confirmed]
 * Command 86 (2 args): EnergyBarrier_Spawn 800dd0a4 creates a list object 5 between the entities (+0x1c) of arg0
 * and arg1 (state +0x56=0). Requires created entities. 2 uses in MISS5 (KJ ENERGY PLOUGH1/2).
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

M2C_UNK EnergyBarrier_Spawn(s32, s32);              /* extern */

s32 Script_Cmd_SpawnEnergyBarrier(s32 arg0, void *arg1) {
    EnergyBarrier_Spawn(M2C_FIELD(M2C_FIELD(arg1, void **, 0), s32 *, 0x1C), M2C_FIELD(M2C_FIELD(arg1, void **, 4), s32 *, 0x1C));
    return 1;
}
