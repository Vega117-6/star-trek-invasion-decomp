#include "common.h"
/** BorgTube_OnElementShipDestroyed @ 0x800D1298 (GAME.OVL) [confirmed]
 * Callback +0x50 of SpawnElementShip: flag 0x40 on element+0x48, RemoveActiveElement, sparks, flash 0xA0/0/0x40,
 * Fx_SpawnShipExplosion, particles, Snd_PlayExplosion, then destructor +0x4c.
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

M2C_UNK BorgTube_RemoveActiveElement(s32, void *);  /* extern */
M2C_UNK Fx_AddScreenFlash(M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Fx_SpawnParticlesRandom(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Fx_SpawnShipExplosion(void *);              /* extern */
M2C_UNK Fx_SpawnSparkBurst(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Snd_PlayExplosion(void *, M2C_UNK);         /* extern */

void BorgTube_OnElementShipDestroyed(void *arg0) {
    void *temp_a1;
    void *temp_s1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x58);
    M2C_FIELD(temp_a1, s32 *, 0x48) = (s32) (M2C_FIELD(temp_a1, s32 *, 0x48) | 0x40);
    temp_s1 = arg0 + 0x14;
    BorgTube_RemoveActiveElement(M2C_FIELD(arg0, s32 *, 0x54), temp_a1);
    Fx_SpawnSparkBurst(temp_s1, 0xC8, 0x80, 0xFFFF, 0xF);
    Fx_AddScreenFlash(0xA0, 0, 0x40);
    Fx_SpawnShipExplosion(arg0);
    Fx_SpawnParticlesRandom(temp_s1, 0x808080, 0x3C, 0x14, 0x186);
    Snd_PlayExplosion(temp_s1, -2);
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
