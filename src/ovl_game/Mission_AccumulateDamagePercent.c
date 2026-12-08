#include "common.h"
/** Mission_AccumulateDamagePercent @ 0x80095998 (GAME.OVL) [confirmed]
 * Verified pointer in event descriptor 0 (ShotAt) 801199e4+0x10 (entry 801199f4, with 80095980 at +0xc and
 * 80095a00 at +0x14): for each member adds Mission_GetShieldDamagePercent into 8011c2b4 and
 * Mission_GetHullDamagePercent into 8011c266, returns 1.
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

s32 Mission_GetHullDamagePercent(M2C_UNK);          /* extern */
s32 Mission_GetShieldDamagePercent(M2C_UNK);        /* extern */
extern u16 D_8011C266;
extern u16 D_8011C2B4;

s32 Mission_AccumulateDamagePercent(s32 arg0, M2C_UNK arg1) {
    D_8011C2B4 += Mission_GetShieldDamagePercent(arg1);
    D_8011C266 += Mission_GetHullDamagePercent(arg1);
    return 1;
}
