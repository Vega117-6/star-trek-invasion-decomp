/** Fx_SpawnExplosionAtPoint @ 0x800234FC (SLUS_009.24) [confirmed]
 * one-line wrapper: FUN_8010a5d8 = Fx_SpawnExplosionAt(0, pos, -2), i.e. an explosion with no object and scale
 * -2; the extra arguments passed by callers (size, colour 0x808080 in Fx_UpdateExplosionCluster and
 * Borg_UpdateSphere) are ignored because the wrapper only uses param_1; 10 callers (Borg, Proj_DefaultImpact,
 * Weapon_ApplyAreaDamage, Tractor_PlayContactEffect, Script_Cmd_Flash...).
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

M2C_UNK Fx_SpawnExplosionAt(M2C_UNK, s32, M2C_UNK); /* extern */

void Fx_SpawnExplosionAtPoint(s32 arg0) {
    Fx_SpawnExplosionAt(0, arg0, -2);
}
