#include "common.h"
/** Fx_SpawnPulseRing @ 0x800273A0 (SLUS_009.24) [confirmed]
 * Obj_Create with callback +0x48 = Fx_UpdatePulseRing, colour +0x54 (param_2), radii +0x58/+0x5C = 0x100 (8.8
 * fraction) growing by size*0x460>>8 (+0x60) and size*0x730>>8 (+0x64), duration +0x68 (param_4); only caller
 * Player_Update, when the timer obj+0xCE expires (colour obj+0xD4, duration 0x2D).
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

void *Obj_Create(M2C_UNK, s32, s32, s32, s32);      /* extern */
extern M2C_UNK Fx_UpdatePulseRing;

void Fx_SpawnPulseRing(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s32 *, 4), M2C_FIELD(arg0, s32 *, 8), 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Fx_UpdatePulseRing;
    M2C_FIELD(temp_v0, s32 *, 0x60) = (s32) ((s32) (arg2 * 0x460) >> 8);
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x64) = (s32) ((s32) (arg2 * 0x730) >> 8);
    M2C_FIELD(temp_v0, s32 *, 0x58) = 0x100;
    M2C_FIELD(temp_v0, s32 *, 0x5C) = 0x100;
    M2C_FIELD(temp_v0, s32 *, 0x68) = arg3;
}
