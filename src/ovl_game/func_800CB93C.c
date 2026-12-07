/** Snd_RestartAllLoops @ 0x800CB93C (GAME.OVL) [confirmed]
 * Read: calls in order Snd_StartEngineLoops, Beam_RestartSounds, Borg_ResumeBeamSound, Tractor_RestartSounds,
 * Weapon_ResumeLoopSounds, Snd_RestartWreckageLoops, Snd_UpdateNearbyEngines, Snd_UpdatePlayerEngine,
 * Fx_ResumeShockwaveSounds, Snd_KeyOnWarbleVoices.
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

M2C_UNK Beam_RestartSounds();                       /* extern */
M2C_UNK Borg_ResumeBeamSound();                     /* extern */
M2C_UNK Fx_ResumeShockwaveSounds();                 /* extern */
M2C_UNK Snd_KeyOnWarbleVoices();                    /* extern */
M2C_UNK Snd_RestartWreckageLoops();                 /* extern */
M2C_UNK Snd_StartEngineLoops();                     /* extern */
M2C_UNK Snd_UpdateNearbyEngines();                  /* extern */
M2C_UNK Snd_UpdatePlayerEngine();                   /* extern */
M2C_UNK Tractor_RestartSounds();                    /* extern */
M2C_UNK Weapon_ResumeLoopSounds();                  /* extern */

void Snd_RestartAllLoops(void) {
    Snd_StartEngineLoops();
    Beam_RestartSounds();
    Borg_ResumeBeamSound();
    Tractor_RestartSounds();
    Weapon_ResumeLoopSounds();
    Snd_RestartWreckageLoops();
    Snd_UpdateNearbyEngines();
    Snd_UpdatePlayerEngine();
    Fx_ResumeShockwaveSounds();
    Snd_KeyOnWarbleVoices();
}
