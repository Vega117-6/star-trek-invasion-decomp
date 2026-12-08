#include "common.h"
/** Spine_OnTurretDestroyed @ 0x800C7778 (GAME.OVL) [confirmed]
 * Installed in +0x50 by NamedObj_SetupSpine 800C6C48: Fx_SpawnShipExplosion, Fx_SpawnSparkBurst(pos +0x14, 0x32,
 * 0x80, 0xFFFF) and destructor +0x4C.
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

M2C_UNK Fx_SpawnShipExplosion();                    /* extern */
M2C_UNK Fx_SpawnSparkBurst(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */

void Spine_OnTurretDestroyed(void *arg0) {
    Fx_SpawnShipExplosion();
    Fx_SpawnSparkBurst(arg0 + 0x14, 0x32, 0x80, 0xFFFF, 0xF);
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
