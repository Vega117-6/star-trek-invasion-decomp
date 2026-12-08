#include "common.h"
/** Ship_ExplodeSimple @ 0x8008970C (GAME.OVL) [confirmed]
 * Read: Obj_Create(+pos), matrix copied, +0x48=Ship_UpdateDelayedFlash, Fx_AddScreenFlash(0xa0 x3),
 * Fx_SpawnWhiteFlash(pos,300), Ship_SpawnDebrisPieces; called by Ship_SpawnWreck for type 'h'.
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

M2C_UNK Fx_AddScreenFlash(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Fx_SpawnWhiteFlash(void *, M2C_UNK);        /* extern */
M2C_UNK Math_CopyMatrixRot(void *, s32);            /* extern */
void *Obj_Create(M2C_UNK, s32, s32, s32, s32);      /* extern */
M2C_UNK Ship_SpawnDebrisPieces(void *);             /* extern */
extern M2C_UNK Ship_UpdateDelayedFlash;

s32 Ship_ExplodeSimple(void *arg0) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, M2C_FIELD(arg0, s32 *, 0x14), M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, s32 *, 0x1C), 1);
    Math_CopyMatrixRot(arg0 + 0x10C, temp_v0 + 0x10C);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ship_UpdateDelayedFlash;
    M2C_FIELD(temp_v0, s32 *, 0xB8) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x54) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x58) = (s32) M2C_FIELD(arg0, s16 *, 0x160);
    Fx_AddScreenFlash(0xA0, 0xA0, 0xA0);
    Fx_SpawnWhiteFlash(arg0 + 0x14, 0x12C);
    Ship_SpawnDebrisPieces(arg0);
    return 1;
}
