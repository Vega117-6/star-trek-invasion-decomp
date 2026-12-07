/** Mission_StartCountdown @ 0x8008B918 (GAME.OVL) [confirmed]
 * Only caller of Script_Cmd_StartCountdown (cmd 40) with arg0*30: Obj_Create at 80058cb8, update 8008b9bc
 * (+0x48), destructor 8008b980 (+0x4c), counter +0x54 = frames+1. Does not destroy a previous countdown (the
 * command does so only with arg0=0).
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

void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern void *D_80058CB8;
extern M2C_UNK Mission_DestroyCountdown;
extern M2C_UNK Mission_UpdateCountdown;

void Mission_StartCountdown(s32 arg0) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, 0, 0, 0, 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Mission_UpdateCountdown;
    M2C_FIELD(temp_v0, M2C_UNK **, 0x4C) = &Mission_DestroyCountdown;
    M2C_FIELD(temp_v0, s32 *, 0x54) = (s32) (arg0 + 1);
    D_80058CB8 = temp_v0;
}
