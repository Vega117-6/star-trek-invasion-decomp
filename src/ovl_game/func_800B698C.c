/** Collision_FreeProbeDirections @ 0x800B698C (GAME.OVL) [confirmed]
 * Mem_Free of the three tables 8011D770, 8011D8A4, 8011D8A8; called in the Game_Main shutdown.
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_8011D770;
extern s32 D_8011D8A4;
extern s32 D_8011D8A8;

void Collision_FreeProbeDirections(void) {
    if (D_8011D770 != 0) {
        Mem_Free(D_8011D770);
    }
    if (D_8011D8A4 != 0) {
        Mem_Free(D_8011D8A4);
    }
    Mem_Free(D_8011D8A8);
}
