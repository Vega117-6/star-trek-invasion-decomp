#include "common.h"
/** Ship_DamageComponent @ 0x800B8650 (GAME.OVL) [confirmed]
 * Called by Beam_HitTestObjects and Collision_ProjectilesVsShipPart: if DAT_80058df0==0 and the part with
 * flag&10==10 subtracts param_4 from points +8 (short), sets +10=2 (hit flash) and below 1 calls
 * Ship_DestroyComponent.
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

M2C_UNK Ship_DestroyComponent();                    /* extern */
extern s16 D_80058DF0;

void Ship_DamageComponent(s32 arg0, void *arg1, s32 arg2, s32 arg3) {
    if ((D_80058DF0 == 0) && ((M2C_FIELD(arg1, s32 *, 0) & 0xA) == 0xA)) {
        M2C_FIELD(arg1, u16 *, 8) = (u16) (M2C_FIELD(arg1, u16 *, 8) - arg3);
        M2C_FIELD(arg1, s16 *, 0xA) = 2;
        if ((s16) M2C_FIELD(arg1, u16 *, 8) <= 0) {
            Ship_DestroyComponent();
        }
    }
}
