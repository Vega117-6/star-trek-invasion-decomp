#include "common.h"
/** Fx_DestroyWreckageChunk @ 0x800C0A70 (GAME.OVL) [confirmed]
 * Verified: Snd_PlayExplosion(+0x14, scale byte +0xD), Fx_SpawnSparkBurst(pos,20,0x80,0xFFFF,15) (color 0xFFFF =
 * R FF G FF, yellow), Fx_SpawnExplosionAtPoint(pos,0,0x808080), Snd_Stop of the loop +0x74, then +0x4C.
 * Installed in +0x50 by Fx_SpawnWreckageChunk; called by BorgTube_OnHazardHit.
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

M2C_UNK Fx_SpawnExplosionAtPoint(void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK Fx_SpawnSparkBurst(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK Snd_PlayExplosion(void *, s8);              /* extern */
M2C_UNK Snd_Stop(s32);                              /* extern */

void Fx_DestroyWreckageChunk(void *arg0) {
    s32 temp_a0;
    void *temp_s0;

    temp_s0 = arg0 + 0x14;
    Snd_PlayExplosion(temp_s0, M2C_FIELD(arg0, s8 *, 0xD));
    Fx_SpawnSparkBurst(temp_s0, 0x14, 0x80, 0xFFFF, 0xF);
    Fx_SpawnExplosionAtPoint(temp_s0, 0, 0x808080);
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x74);
    if (temp_a0 != 0) {
        Snd_Stop(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x74) = 0;
    }
    M2C_FIELD(arg0, M2C_UNK (**)(void *), 0x4C)(arg0);
}
