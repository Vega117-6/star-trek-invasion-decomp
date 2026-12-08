#include "common.h"
/** Proj_ResetIncoming @ 0x80075570 (GAME.OVL) [confirmed]
 * Read: writes 0 to 8011a4d8 and 8011a4dc (per-player counters 0/1); caller Game_Main.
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

extern s32 D_8011A4D8;
extern s32 D_8011A4DC;

void Proj_ResetIncoming(void) {
    D_8011A4D8 = 0;
    D_8011A4DC = 0;
}
