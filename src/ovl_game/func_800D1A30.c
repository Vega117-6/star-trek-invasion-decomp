#include "common.h"
/** BorgTube_DestroyHazard @ 0x800D1A30 (GAME.OVL) [confirmed]
 * Hazard destructor +0x4c: RemoveActiveElement(+0x94 tube, +0x98 element), Snd_Stop of the loop +0x74,
 * Obj_Destroy; installed by SpawnElementHazard.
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
M2C_UNK Obj_Destroy(void *);                        /* extern */
M2C_UNK Snd_Stop(s32);                              /* extern */

void BorgTube_DestroyHazard(void *arg0) {
    s32 temp_a0;

    BorgTube_RemoveActiveElement(M2C_FIELD(arg0, s32 *, 0x94), M2C_FIELD(arg0, s32 *, 0x98));
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x74);
    if (temp_a0 != 0) {
        Snd_Stop(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
    }
    Obj_Destroy(arg0);
}
