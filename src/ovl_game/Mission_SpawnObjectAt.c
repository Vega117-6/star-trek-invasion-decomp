#include "common.h"
/** Mission_SpawnObjectAt @ 0x80084CF4 (GAME.OVL) [confirmed]
 * a0=type name, a1=pointer to 3 ints (x,y,z): creates the record with Mission_SpawnObjectByTypeName and writes
 * the position to record +8/+0xc/+0x10 and to the entity +0x14.. and +0x20.. (current and previous). Callers:
 * Boss_LaunchParasites('Parasite'), Ship_LaunchFighterFromBay('KJ FIGHTER 2').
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

void *Mission_SpawnObjectByTypeName();              /* extern */

void Mission_SpawnObjectAt(s32 arg0, void *arg1) {
    s32 temp_v1;
    s32 temp_v1_2;
    s32 temp_v1_3;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_v0;

    temp_v0 = Mission_SpawnObjectByTypeName();
    temp_v1 = M2C_FIELD(arg1, s32 *, 0);
    temp_a0 = M2C_FIELD(temp_v0, void **, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 8) = temp_v1;
    M2C_FIELD(temp_a0, s32 *, 0x14) = temp_v1;
    M2C_FIELD(temp_a0, s32 *, 0x20) = temp_v1;
    temp_v1_2 = M2C_FIELD(arg1, s32 *, 4);
    temp_a0_2 = M2C_FIELD(temp_v0, void **, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0xC) = temp_v1_2;
    M2C_FIELD(temp_a0_2, s32 *, 0x18) = temp_v1_2;
    M2C_FIELD(temp_a0_2, s32 *, 0x24) = temp_v1_2;
    temp_v1_3 = M2C_FIELD(arg1, s32 *, 8);
    temp_a0_3 = M2C_FIELD(temp_v0, void **, 0x1C);
    M2C_FIELD(temp_v0, s32 *, 0x10) = temp_v1_3;
    M2C_FIELD(temp_a0_3, s32 *, 0x1C) = temp_v1_3;
    M2C_FIELD(temp_a0_3, s32 *, 0x28) = temp_v1_3;
}
