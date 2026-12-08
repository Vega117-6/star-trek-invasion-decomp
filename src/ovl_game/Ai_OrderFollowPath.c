#include "common.h"
/** Ai_OrderFollowPath @ 0x800A79AC (GAME.OVL) [confirmed]
 * Order 9: slot+8 = path node, slot+0xC = % speed (Ai_InitPathFollow(ship,0,node,pct,0,state 2)), slot+0x10 =
 * object from which to take the offset (entity - placed) into obj+0x6C (-1 = none); installs
 * Ai_UpdateFollowPathOrder, Ai_PlanPathBraking, Ai_UpdatePathAimPoint. Corrects the previous note (arg2 is the
 * speed, not a second path).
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

void *Ai_InitPathFollow(s32, M2C_UNK, s32, s32, s32, s32); /* extern */
M2C_UNK Ai_PlanPathBraking(void *, void *);         /* extern */
M2C_UNK Ai_UpdatePathAimPoint(void *, void *);      /* extern */
M2C_UNK Vec3_Sub(void *, s32, void *);              /* extern */
extern M2C_UNK Ai_UpdateFollowPathOrder;

void Ai_OrderFollowPath(void *arg0) {
    s32 temp_a1;
    void *temp_a2;
    void *temp_s0;
    void *temp_v0;

    temp_v0 = Ai_InitPathFollow(M2C_FIELD(arg0, s32 *, 4), 0, M2C_FIELD(arg0, s32 *, 8), M2C_FIELD(arg0, s32 *, 0xC), 0, 2);
    if (temp_v0 != NULL) {
        temp_a2 = M2C_FIELD(arg0, void **, 0x10);
        if (temp_a2 != (void *)-1) {
            temp_a1 = M2C_FIELD(temp_a2, s32 *, 0x1C);
            if (temp_a1 != 0) {
                Vec3_Sub(temp_v0 + 0x6C, temp_a1 + 0x14, temp_a2 + 8);
            }
        }
        M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Ai_UpdateFollowPathOrder;
        temp_s0 = temp_v0 + 0x54;
        Ai_PlanPathBraking(temp_v0, temp_s0);
        Ai_UpdatePathAimPoint(temp_v0, temp_s0);
    }
}
