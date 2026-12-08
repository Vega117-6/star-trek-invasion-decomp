#include "common.h"
/** Script_SetShipHidden @ 0x800A4C68 (GAME.OVL) [confirmed]
 * Callback for live ship: arg 0 = Ship_ForceVisible (restores drawing +0x44->+0x40, clears 0x400010 from +0xfc),
 * !=0 = Ship_ForceHidden (null drawing, flag 0x10, closes linked effects). Flag 0x10 excludes the ship from
 * targets in Mission_Pick*InRange.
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

s32 Ai_IsPlacedObjectAlive();                       /* extern */
M2C_UNK Ship_ForceHidden(s32);                      /* extern */
M2C_UNK Ship_ForceVisible(s32);                     /* extern */

s32 Script_SetShipHidden(void *arg0, s32 *arg1) {
    s32 temp_s1;

    temp_s1 = *arg1;
    if (Ai_IsPlacedObjectAlive() != 0) {
        if (temp_s1 == 0) {
            Ship_ForceVisible(M2C_FIELD(arg0, s32 *, 0x1C));
            return 1;
        }
        Ship_ForceHidden(M2C_FIELD(arg0, s32 *, 0x1C));
        goto block_4;
    }
block_4:
    return 1;
}
