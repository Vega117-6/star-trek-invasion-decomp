/** Ai_GetPathPoint @ 0x800814D8 (GAME.OVL) [confirmed]
 * Path_EvalPoint(buffer ext+0x7C, out, index) and adds the Vec3 offset obj+0x54+0x18 (= obj+0x6C, zeroed in
 * Ai_InitPathFollow and written by order 9 with arg3). Called by Ai_FollowPath, Ai_PlanPathBraking,
 * Ai_ComputeBrakeIndex, Ai_UpdatePathAimPoint, Path_InitSegment. That it is a formation offset is a hypothesis.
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

M2C_UNK Path_EvalPoint();                           /* extern */
M2C_UNK Vec3_AddInPlace(M2C_UNK, s32);              /* extern */

void Ai_GetPathPoint(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    Path_EvalPoint();
    if (arg3 != 0) {
        Vec3_AddInPlace(arg1, arg3 + 0x18);
    }
}
