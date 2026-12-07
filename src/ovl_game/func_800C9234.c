/** Versus_DrawScoreOnly @ 0x800C9234 (GAME.OVL) [confirmed]
 * Read: Text_SetFont(2), Text_SetColor and Versus_DrawScore if 0x80059072 == 0.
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

M2C_UNK Text_SetColor(M2C_UNK);                     /* extern */
M2C_UNK Text_SetFont(M2C_UNK);                      /* extern */
M2C_UNK Versus_DrawScore();                         /* extern */
extern s16 D_80059072;

void Versus_DrawScoreOnly(void) {
    Text_SetFont(2);
    Text_SetColor(0x808080);
    if (D_80059072 == 0) {
        Versus_DrawScore();
    }
}
