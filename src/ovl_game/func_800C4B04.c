/** Asteroid_ClearState @ 0x800C4B04 (GAME.OVL) [confirmed]
 * Zeroes the asteroid global pointers and counters (pool da30, active list da34, backdrop da3c/da40, totals
 * da84/da88/da8a, large model da86, init flag da98); called once in Game_Main 8006CFEC.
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

extern s32 D_8011DA30;
extern s32 D_8011DA34;
extern s32 D_8011DA3C;
extern s32 D_8011DA40;
extern s16 D_8011DA84;
extern s16 D_8011DA86;
extern s16 D_8011DA88;
extern s16 D_8011DA8A;
extern s16 D_8011DA98;

void Asteroid_ClearState(void) {
    D_8011DA30 = 0;
    D_8011DA34 = 0;
    D_8011DA84 = 0;
    D_8011DA86 = 0;
    D_8011DA98 = 0;
    D_8011DA3C = 0;
    D_8011DA40 = 0;
    D_8011DA88 = 0;
    D_8011DA8A = 0;
}
