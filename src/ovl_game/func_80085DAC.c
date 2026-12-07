/** Debris_ExplodeChunk @ 0x80085DAC (GAME.OVL) [confirmed]
 * Verified: 2 x (Snd_PickExplosionLarge + Snd_PlayAtPosition on +0x14), Fx_SpawnShipExplosion(object), then
 * +0x4C; installed in +0x50 by Ship_BreakApart (r.137 and r.262) and by 80089250 (r.90)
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

M2C_UNK Fx_SpawnShipExplosion(void *);              /* extern */
s32 Snd_PickExplosionLarge();                       /* extern */
M2C_UNK Snd_PlayAtPosition(s32, s32);               /* extern */

void Debris_ExplodeChunk(void *arg0) {
    s32 temp_s1;

    temp_s1 = arg0 + 0x14;
    Snd_PlayAtPosition(temp_s1, Snd_PickExplosionLarge());
    Snd_PlayAtPosition(temp_s1, Snd_PickExplosionLarge());
    Fx_SpawnShipExplosion(arg0);
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
