#include "common.h"
/** Radar_Init @ 0x800A51C4 (GAME.OVL) [confirmed]
 * Only caller Game_Main: writes 8011d5a0=0x1a, 8011d5a4=0xc1 (radar centre used by Radar_Draw as x and y),
 * 8011d5a8=0x1a, 5aa=0x270, 5ac=0x6d0 and 8011d5bc=1.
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

extern s32 D_8011D5A0;
extern s32 D_8011D5A4;
extern s16 D_8011D5A8;
extern s16 D_8011D5AA;
extern s16 D_8011D5AC;
extern s16 D_8011D5BC;

void Radar_Init(void) {
    D_8011D5A8 = 0x1A;
    D_8011D5AA = 0x270;
    D_8011D5AC = 0x6D0;
    D_8011D5A0 = 0x1A;
    D_8011D5A4 = 0xC1;
    D_8011D5BC = 1;
}
