/** Proj_DrawModelShots @ 0x800E08EC (GAME.OVL) [guessed]
 * Iterates list 8011A4C4 (link +0x60) and draws Model_DrawAt(8011E152) but has no callers: probably dead code,
 * role unclear.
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

M2C_UNK Model_DrawAt(s16, void *, void *, M2C_UNK, s32, s32, s32); /* extern */
extern void *D_8011A4C4;
extern s16 D_8011E152;

void Proj_DrawModelShots(void) {
    void *var_s0;

    var_s0 = D_8011A4C4;
    if (var_s0 != NULL) {
        do {
            if (M2C_FIELD(var_s0, u8 *, 0) != 0) {
                Model_DrawAt(D_8011E152, var_s0 + 0x2C, var_s0 + 0x18, -1, 0, 0, 1);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x60);
        } while (var_s0 != NULL);
    }
}
