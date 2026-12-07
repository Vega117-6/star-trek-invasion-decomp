/** BorgTube_ResetPickup @ 0x80102180 (GAME.OVL) [confirmed]
 * Zeroes the DAT 8011fd90, the only pickup ship created by SpawnPickup (80104ed4); called from Borg_InitLevel.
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

extern s32 D_8011FD90;

void BorgTube_ResetPickup(void) {
    D_8011FD90 = 0;
}
