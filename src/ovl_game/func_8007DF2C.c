/** Proj_BreakHomingLocks @ 0x8007DF2C (GAME.OVL) [confirmed]
 * Read: scans lists 8011a4a8 and 8011a4c0; for live projectiles with +0x74==ship: Unregister, clears +0x74,
 * counter +0x8d/+0x78=0x5a, recomputes velocity +0x44..4C = matrix column
 * (+0x1c,+0x22,+0x28)*speed(+0x8e/+0x7c)>>12 (flies straight).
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

M2C_UNK Proj_UnregisterIncoming(void *, s32);       /* extern */
extern void *D_8011A4A8;
extern void *D_8011A4C0;

void Proj_BreakHomingLocks(s32 arg0, s32 arg1) {
    s32 var_a1;
    void *temp_v1;
    void *var_s0;
    void *var_s0_2;

    var_a1 = arg1;
    var_s0 = D_8011A4A8;
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, u8 *, 0) != 0) && (M2C_FIELD(var_s0, s32 *, 0x74) == arg0)) {
                Proj_UnregisterIncoming(var_s0, var_a1);
                temp_v1 = M2C_FIELD(var_s0, void **, 0x58);
                M2C_FIELD(var_s0, s32 *, 0x74) = 0;
                M2C_FIELD(var_s0, s8 *, 0x8D) = 0x5A;
                if (temp_v1 != NULL) {
                    M2C_FIELD(temp_v1, s16 *, 0x12) = 1;
                }
                var_a1 = M2C_FIELD(var_s0, s16 *, 0x1C) * M2C_FIELD(var_s0, u16 *, 0x8E);
                M2C_FIELD(var_s0, s32 *, 0x44) = (s32) (var_a1 >> 0xC);
                M2C_FIELD(var_s0, s32 *, 0x48) = (s32) ((s32) (M2C_FIELD(var_s0, s16 *, 0x22) * M2C_FIELD(var_s0, u16 *, 0x8E)) >> 0xC);
                M2C_FIELD(var_s0, s32 *, 0x4C) = (s32) ((s32) (M2C_FIELD(var_s0, s16 *, 0x28) * M2C_FIELD(var_s0, u16 *, 0x8E)) >> 0xC);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x60);
        } while (var_s0 != NULL);
    }
    var_s0_2 = D_8011A4C0;
    if (var_s0_2 != NULL) {
        do {
            if ((M2C_FIELD(var_s0_2, u8 *, 0) != 0) && (M2C_FIELD(var_s0_2, s32 *, 0x74) == arg0)) {
                Proj_UnregisterIncoming(var_s0_2, var_a1);
                var_a1 = M2C_FIELD(var_s0_2, s16 *, 0x1C) * M2C_FIELD(var_s0_2, u16 *, 0x7C);
                M2C_FIELD(var_s0_2, s32 *, 0x74) = 0;
                M2C_FIELD(var_s0_2, s8 *, 0x78) = 0x5A;
                M2C_FIELD(var_s0_2, s32 *, 0x44) = (s32) (var_a1 >> 0xC);
                M2C_FIELD(var_s0_2, s32 *, 0x48) = (s32) ((s32) (M2C_FIELD(var_s0_2, s16 *, 0x22) * M2C_FIELD(var_s0_2, u16 *, 0x7C)) >> 0xC);
                M2C_FIELD(var_s0_2, s32 *, 0x4C) = (s32) ((s32) (M2C_FIELD(var_s0_2, s16 *, 0x28) * M2C_FIELD(var_s0_2, u16 *, 0x7C)) >> 0xC);
            }
            var_s0_2 = M2C_FIELD(var_s0_2, void **, 0x60);
        } while (var_s0_2 != NULL);
    }
}
