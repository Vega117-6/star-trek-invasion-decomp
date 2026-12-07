/** Script_RaiseCameraReached @ 0x800AD7AC (GAME.OVL) [confirmed]
 * If the record is non-null raises event 3 on node *record (u16 +0 of the object) with no arguments nor
 * propagation. Cutscene_Update calls it at each end of path segment on end_obj, at the end of a shot (twice on
 * the last segment) and on the fixed camera.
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

M2C_UNK Script_RaiseEvent(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */

void Script_RaiseCameraReached(s32 *arg0) {
    if (arg0 != NULL) {
        Script_RaiseEvent(*arg0, 0xFF, 3, 0, 0);
    }
}
