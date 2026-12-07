/** Fx_InitSpaceDebris @ 0x80090278 (GAME.OVL) [confirmed]
 * Verified: clears 0x8011B7E0 (field pointer) and 0x8011B7E4 (count); called by Game_Main at init.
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

extern s32 D_8011B7E0;
extern s32 D_8011B7E4;

void Fx_InitSpaceDebris(void) {
    D_8011B7E0 = 0;
    D_8011B7E4 = 0;
}
