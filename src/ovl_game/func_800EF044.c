/** Shield_ActivateDome @ 0x800EF044 (GAME.OVL) [confirmed]
 * 8011e540=1 8011e548=0 8011e544=param and Model_TagPolysByHeight, without resizing; only caller
 * NamedObj_SetupCdspstn 800c88d4 (name CDSPSTN).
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

M2C_UNK Model_TagPolysByHeight();                   /* extern */
extern s32 D_8011E540;
extern s32 D_8011E544;
extern s32 D_8011E548;

void Shield_ActivateDome(s32 arg0) {
    D_8011E544 = arg0;
    D_8011E540 = 1;
    D_8011E548 = 0;
    Model_TagPolysByHeight();
}
