/** Fx_CreateExplosionCluster @ 0x80026238 (SLUS_009.24) [confirmed]
 * Obj_Create at the given position, update callback +0x48 = Fx_UpdateExplosionCluster (not +0x40), duration
 * +0xB8 (param_2), radius +0x54 (param_3), percentage probability +0x58 (param_4); only caller Borg_UpdateSphere
 * with (30 frames, radius 3000, 25%), together with Fx_AddScreenFlash(0x70), Fx_SpawnExplosionAtPoint and
 * Fx_SpawnExplosionFlash.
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

void *Obj_Create(M2C_UNK, s32, s32, s32, s32);      /* extern */
extern M2C_UNK Fx_UpdateExplosionCluster;

void Fx_CreateExplosionCluster(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Fx_UpdateExplosionCluster;
    M2C_FIELD(temp_v0, s32 *, 0xB8) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg2;
    M2C_FIELD(temp_v0, s32 *, 0x58) = arg3;
}
