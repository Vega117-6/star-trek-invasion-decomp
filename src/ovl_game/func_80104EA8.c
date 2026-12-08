#include "common.h"
/** BorgTube_OnPickupDestroyed @ 0x80104EA8 (GAME.OVL) [confirmed]
 * Callback +0x50 installed by SpawnPickup (like OnElementShipDestroyed for ships): only calls
 * RemoveActiveElement(+0x94 tube, +0x98 element)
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

M2C_UNK BorgTube_RemoveActiveElement(s32, s32);     /* extern */

void BorgTube_OnPickupDestroyed(void *arg0) {
    BorgTube_RemoveActiveElement(M2C_FIELD(arg0, s32 *, 0x94), M2C_FIELD(arg0, s32 *, 0x98));
}
