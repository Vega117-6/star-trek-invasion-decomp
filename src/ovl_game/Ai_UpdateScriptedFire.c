#include "common.h"
/** Ai_UpdateScriptedFire @ 0x80093E78 (GAME.OVL) [confirmed]
 * Read: every frame (Game_Main 8006CFEC), for the ships of list 1 that are not hidden (+0xFC&0x10 off) it scans
 * list ext+0x94 (entries 0x18: radius, target set, period +0x10, variation +0x14); when the timer expires it
 * picks a target (Mission_PickRefTargetInRange) and calls Ai_FireBeamAtTarget; then ext+0x98 with
 * Ai_FireTurretAtSet. Fed by orders 23 and 36.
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

M2C_UNK Ai_FireBeamAtTarget(void *, s32);           /* extern */
M2C_UNK Ai_FireTurretAtSet(void *, void *);         /* extern */
s32 Math_RandRange(M2C_UNK, s32);                   /* extern */
s32 Mission_PickRefTargetInRange(void *, s32, s32); /* extern */
void *Obj_GetListHead(M2C_UNK);                     /* extern */

void Ai_UpdateScriptedFire(void) {
    u16 temp_v0;
    u16 temp_v0_2;
    void *temp_a1;
    void *temp_a2;
    void *temp_v1;
    void *var_s0;
    void *var_s0_2;
    void *var_s1;

    var_s1 = Obj_GetListHead(1);
    if (var_s1 != NULL) {
        do {
            temp_v1 = M2C_FIELD(var_s1, void **, 0);
            if ((temp_v1 != NULL) && !(M2C_FIELD(var_s1, s32 *, 0xFC) & 0x10)) {
                temp_a2 = M2C_FIELD(temp_v1, void **, 0x94);
                if (temp_a2 != NULL) {
                    var_s0 = temp_a2;
                    do {
                        if (M2C_FIELD(var_s0, s16 *, 0xC) != 0) {
                            temp_v0 = M2C_FIELD(var_s0, u16 *, 0x12) - 1;
                            M2C_FIELD(var_s0, u16 *, 0x12) = temp_v0;
                            if ((temp_v0 << 0x10) <= 0) {
                                Ai_FireBeamAtTarget(var_s1, Mission_PickRefTargetInRange(var_s1, M2C_FIELD(var_s0, s32 *, 4), M2C_FIELD(var_s0, s32 *, 0)));
                                M2C_FIELD(var_s0, u16 *, 0x12) = (u16) M2C_FIELD(var_s0, u16 *, 0x10);
                                M2C_FIELD(var_s0, u16 *, 0x12) = (u16) (M2C_FIELD(var_s0, u16 *, 0x12) + Math_RandRange(0, M2C_FIELD(var_s0, s16 *, 0x14) * 0x1E));
                            }
                        }
                        var_s0 = M2C_FIELD(var_s0, void **, 8);
                    } while (var_s0 != NULL);
                }
                temp_a1 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0), void **, 0x98);
                if (temp_a1 != NULL) {
                    var_s0_2 = temp_a1;
                    do {
                        temp_v0_2 = M2C_FIELD(var_s0_2, u16 *, 0x12) - 1;
                        M2C_FIELD(var_s0_2, u16 *, 0x12) = temp_v0_2;
                        if ((temp_v0_2 << 0x10) <= 0) {
                            Ai_FireTurretAtSet(var_s1, var_s0_2);
                            M2C_FIELD(var_s0_2, u16 *, 0x12) = (u16) M2C_FIELD(var_s0_2, u16 *, 0x10);
                            M2C_FIELD(var_s0_2, u16 *, 0x12) = (u16) (M2C_FIELD(var_s0_2, u16 *, 0x12) + Math_RandRange(0, M2C_FIELD(var_s0_2, s16 *, 0x14) * 0x1E));
                        }
                        var_s0_2 = M2C_FIELD(var_s0_2, void **, 8);
                    } while (var_s0_2 != NULL);
                }
            }
            var_s1 = M2C_FIELD(var_s1, void **, 0x130);
        } while (var_s1 != NULL);
    }
}
