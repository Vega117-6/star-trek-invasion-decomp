#include "common.h"
/** Script_CountAffected @ 0x800A004C (GAME.OVL) [confirmed]
 * Stores the object into 8011d598 if it is 0, then 8011d590++ (byte); only caller Script_ApplyToShip. GAME.OVL
 * scan: 8011d598/8011d590 are written only here, in Script_ApplyToTargetReset/NoGroup: no reader (vestigial).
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

extern u8 D_8011D590;
extern s32 D_8011D598;

void Script_CountAffected(s32 arg0) {
    if (D_8011D598 == 0) {
        D_8011D598 = arg0;
    }
    D_8011D590 += 1;
}
