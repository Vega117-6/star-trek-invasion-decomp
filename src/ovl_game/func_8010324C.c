/** Obj_GetPartOriginWorld @ 0x8010324C (GAME.OVL) [confirmed]
 * Calls Model_NodeToWorld(obj, null vector Vec3_Zero, part, out): world origin of the part's node; callers
 * BorgTube_InitElementMotion and Obj_TransferPointBetweenParts.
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

M2C_UNK Model_NodeToWorld(s32, M2C_UNK *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Vec3_Zero(M2C_UNK *);                       /* extern */

void Obj_GetPartOriginWorld(s32 arg0, M2C_UNK arg1, M2C_UNK arg2) {
    s32 sp10[3];

    Vec3_Zero((void *)sp10);
    Model_NodeToWorld(arg0, (void *)sp10, arg1, arg2);
}
