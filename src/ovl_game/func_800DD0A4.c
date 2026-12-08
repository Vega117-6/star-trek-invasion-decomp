#include "common.h"
/** EnergyBarrier_Spawn @ 0x800DD0A4 (GAME.OVL) [confirmed]
 * Obj_Create(0,0,0,0,5) = object in list 5, writes +0x78=0xffff (no flicker), +0x58/+0x5c = the two ships,
 * +0x56=0 (off) and callback +0x48=EnergyBarrier_InitTrails; only caller Script_Cmd_SpawnEnergyBarrier 800a2110
 * (command 86).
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK EnergyBarrier_InitTrails;

void EnergyBarrier_Spawn(s32 arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, 0, 0, 0, 5);
    M2C_FIELD(temp_v0, s16 *, 0x78) = -1;
    M2C_FIELD(temp_v0, s32 *, 0x58) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x5C) = arg1;
    M2C_FIELD(temp_v0, s16 *, 0x56) = 0;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &EnergyBarrier_InitTrails;
}
