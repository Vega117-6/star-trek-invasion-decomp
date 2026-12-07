/** BorgTube_OpenDoor @ 0x800D4624 (GAME.OVL) [confirmed]
 * If the door flags (struct 0x38) & 0x22 ==0 sets flag 4 (opening), clears 1, callback +0x34 = 800d44c8,
 * Snd_PlayAtPosition 0x50; callers CollectNearbyNodes, Borg_InitLevel, Borg_UpdateCoreDeathSequence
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

M2C_UNK Snd_PlayAtPosition(void *, M2C_UNK);        /* extern */
extern M2C_UNK func_800D44C8;

void BorgTube_OpenDoor(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0);
    if (!(temp_v1 & 0x22)) {
        M2C_FIELD(arg0, s32 *, 0) = (s32) ((temp_v1 & ~1) | 4);
        M2C_FIELD(arg0, M2C_UNK **, 0x34) = &func_800D44C8;
        Snd_PlayAtPosition(arg0 + 4, 0x50);
    }
}
