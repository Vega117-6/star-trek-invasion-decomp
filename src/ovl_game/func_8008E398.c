/** Fx_StartObjectEmitter @ 0x8008E398 (GAME.OVL) [confirmed]
 * Verified: if param_6!=0 Obj_Create (type 'e' 0x65 at +0xC, +0x48=Fx_UpdateObjectEmitter), +0x54=param_1
 * (object), +0x58=param_2 (particle count), +0x5C=param_3 (color), +0x60=Math_IntPow(param_4,2) (0 = burst mode,
 * otherwise jet), +0x64 = IntPow of a field never initialized (suspect decompilation), +0x68=param_6*3 (fade),
 * +0x6C=param_7*30/100 (interval), +0x70=1, +0x74=param_8 (number of emissions, 0=infinite). Called by
 * Script_Cmd_StartEmitter (800a2680).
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

s32 Math_IntPow(s32, M2C_UNK);                      /* extern */
void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern M2C_UNK Fx_UpdateObjectEmitter;

void Fx_StartObjectEmitter(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    void *temp_v0;

    if (arg5 != 0) {
        temp_v0 = Obj_Create(0, 0, 0, 0, 1);
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Fx_UpdateObjectEmitter;
        M2C_FIELD(temp_v0, s8 *, 0xC) = 0x65;
        M2C_FIELD(temp_v0, s32 *, 0x54) = arg0;
        M2C_FIELD(temp_v0, s32 *, 0x58) = arg1;
        M2C_FIELD(temp_v0, s32 *, 0x5C) = arg2;
        M2C_FIELD(temp_v0, s32 *, 0x64) = Math_IntPow(M2C_FIELD(temp_v0, s32 *, 0x64), 2);
        M2C_FIELD(temp_v0, s32 *, 0x68) = (s32) (arg5 * 3);
        M2C_FIELD(temp_v0, s32 *, 0x60) = Math_IntPow(arg3, 2);
        M2C_FIELD(temp_v0, s32 *, 0x70) = 1;
        M2C_FIELD(temp_v0, s32 *, 0x74) = arg7;
        M2C_FIELD(temp_v0, s32 *, 0x6C) = (s32) ((arg6 * 0x1E) / 100);
    }
}
