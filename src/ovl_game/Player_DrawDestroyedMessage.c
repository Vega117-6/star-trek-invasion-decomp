#include "common.h"
/** Player_DrawDestroyedMessage @ 0x80076AE4 (GAME.OVL) [confirmed]
 * Draw callback of Player_UpdateDeathSequence. With the mission still active, centers Player Craft Destroyed at
 * y=55 with font 2 and color 0xA0A0A0, only in the viewport of the destroyed ship.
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

M2C_UNK Text_DrawCentered(s32, M2C_UNK);            /* extern */
M2C_UNK Text_SetColor(M2C_UNK);                     /* extern */
M2C_UNK Text_SetFont(M2C_UNK);                      /* extern */
extern s32 D_8004F928;
extern s16 D_80058DCC;
extern s16 D_80058DCE;
extern s32 D_80115ED8;
extern s32 g_PlayerShips;

void Player_DrawDestroyedMessage(s32 arg0) {
    if ((D_80058DCE == 0) && (((arg0 == g_PlayerShips) && (D_80058DCC == 0)) || ((arg0 == D_80115ED8) && (D_80058DCC != 0)))) {
        Text_SetFont(2);
        Text_SetColor(0xA0A0A0);
        Text_DrawCentered(D_8004F928, 0x37);
    }
}
