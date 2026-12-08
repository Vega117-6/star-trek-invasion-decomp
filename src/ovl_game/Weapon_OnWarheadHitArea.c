#include "common.h"
/** Weapon_OnWarheadHitArea @ 0x800B11B8 (GAME.OVL) [confirmed]
 * Read and verified: 800b122c case 0x13 (ENHANCED TRILITHIUM WARHEAD) installs +0x54; clears 80116A1C/A20 for
 * the player, Proj_DefaultImpact and Weapon_ApplyAreaDamage.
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

M2C_UNK Proj_DefaultImpact(void *);                 /* extern */
M2C_UNK Weapon_ApplyAreaDamage(void *);             /* extern */
extern s32 D_80116A1C;
extern s32 D_80116A20;

void Weapon_OnWarheadHitArea(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), s32 *, 0xFC);
    if (temp_v1 & 0x20000) {
        D_80116A1C = 0;
    } else if (temp_v1 & 0x40000) {
        D_80116A20 = 0;
    }
    Proj_DefaultImpact(arg0);
    Weapon_ApplyAreaDamage(arg0);
}
