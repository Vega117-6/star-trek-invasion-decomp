#include "common.h"
/** Proj_SavePrevPositions @ 0x8006EF20 (GAME.OVL) [confirmed]
 * Scans the active global list g8011a1e4 (next +0x68) and for each projectile with byte +0 != 0 copies pos
 * +0x2c..0x34 to +0x38..0x40 (previous position); called by Game_Main.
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

extern void *D_8011A1E4;

void Proj_SavePrevPositions(void) {
    void *var_a1;

    var_a1 = D_8011A1E4;
    if (var_a1 != NULL) {
        do {
            if (M2C_FIELD(var_a1, u8 *, 0) != 0) {
                M2C_FIELD(var_a1, s32 *, 0x38) = (s32) M2C_FIELD(var_a1, s32 *, 0x2C);
                M2C_FIELD(var_a1, s32 *, 0x3C) = (s32) M2C_FIELD(var_a1, s32 *, 0x30);
                M2C_FIELD(var_a1, s32 *, 0x40) = (s32) M2C_FIELD(var_a1, s32 *, 0x34);
            }
            var_a1 = M2C_FIELD(var_a1, void **, 0x68);
        } while (var_a1 != NULL);
    }
}
