#include "common.h"
/** Player_UpdateTurretDeath @ 0x800DF4B0 (GAME.OVL) [confirmed]
 * Callback of Player_OnTurretDestroyed. Shows "Typhon Destroyed" at y=30 during the first 90 frames if the
 * mission is still active. Increments Obj+0xB8 and after 120 frames calls Mission_Fail(6).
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

M2C_UNK Mission_Fail(M2C_UNK);                      /* extern */
M2C_UNK Text_DrawCentered(s32, M2C_UNK);            /* extern */
M2C_UNK Text_SetColor(M2C_UNK);                     /* extern */
M2C_UNK Text_SetFont(M2C_UNK);                      /* extern */
extern s32 D_8004F918;
extern s16 D_80058DCE;

void Player_UpdateTurretDeath(void *arg0) {
    s32 temp_v0;

    if ((D_80058DCE == 0) && (M2C_FIELD(arg0, s32 *, 0xB8) < 0x5A)) {
        Text_SetFont(2);
        Text_SetColor(0x808080);
        Text_DrawCentered(D_8004F918, 0x1E);
    }
    temp_v0 = M2C_FIELD(arg0, s32 *, 0xB8) + 1;
    M2C_FIELD(arg0, s32 *, 0xB8) = temp_v0;
    if (temp_v0 >= 0x78) {
        Mission_Fail(6);
    }
}
