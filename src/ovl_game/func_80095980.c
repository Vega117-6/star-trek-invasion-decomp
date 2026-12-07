/** Mission_ResetDamageAccumulators @ 0x80095980 (GAME.OVL) [confirmed]
 * Callback +0xC of event descriptor 0 (pointer to 0x801199F0): zeroes the sums 0x8011C2B4 (shield %) and
 * 0x8011C266 (hull %) and returns 1. Paired with Mission_AccumulateDamagePercent (+0x10) and
 * Mission_AverageDamagePercent (+0x14). Not a function in Ghidra.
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

extern s16 D_8011C266;
extern s16 D_8011C2B4;

s32 Mission_ResetDamageAccumulators(void) {
    D_8011C2B4 = 0;
    D_8011C266 = 0;
    return 1;
}
