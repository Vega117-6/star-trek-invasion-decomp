#include "common.h"
/** Weapon_PatchDefinitions @ 0x80097760 (GAME.OVL) [confirmed]
 * Read: writes 3 into weapon table 8011C308+0x118 and 2000 into +0x108, i.e. entry 5 (base 0x104) fields +0x14
 * (duration 3 s) and +0x04 (speed 2000); consistent with docs/ships.md 3.1; called by Game_Main.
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

extern void *D_8011C308;

void Weapon_PatchDefinitions(void) {
    M2C_FIELD(D_8011C308, s16 *, 0x118) = 3;
    M2C_FIELD(D_8011C308, s16 *, 0x108) = 0x7D0;
}
