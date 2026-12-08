#include "common.h"
/** Mother_OnDestroyed @ 0x800C6874 (GAME.OVL) [confirmed]
 * Installed in +0x50 by the handler 800C68A4 of the MOTHER object (table 80116EF0, disasm: sw 0x6874 in +0x50
 * and +0x104|=8): zeroes 8011FC98 and 80058E00, the same flags that Boss_UpdateEnergyNet 80101844 zeroes at
 * state 5, then Ship_OnDestroyed.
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

M2C_UNK Ship_OnDestroyed();                         /* extern */
extern M2C_UNK D_80058DFE;
extern s8 D_8011FC98;

void Mother_OnDestroyed(void) {
    D_8011FC98 = 0;
    M2C_FIELD(&D_80058DFE, s16 *, 2) = 0;
    Ship_OnDestroyed();
}
