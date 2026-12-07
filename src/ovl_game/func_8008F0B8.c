/** Hud_ShowControlIcon @ 0x8008F0B8 (GAME.OVL) [confirmed]
 * Obj_Create(0,x=param_3,y=param_4,0,7) with update Hud_UpdateControlIcon, icon index in +0x54 (param_1),
 * duration in +0xB8 (param_2), counter +0x58; called by Script_Cmd_ShowControlIcon.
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
extern M2C_UNK Hud_UpdateControlIcon;

void Hud_ShowControlIcon(s32 arg0, s32 arg1, M2C_UNK arg2, M2C_UNK arg3) {
    void *temp_v0;

    temp_v0 = Obj_Create(0, arg2, arg3, 0, 7);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Hud_UpdateControlIcon;
    M2C_FIELD(temp_v0, s32 *, 0xB8) = arg1;
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg0;
    M2C_FIELD(temp_v0, s32 *, 0x58) = 0;
}
