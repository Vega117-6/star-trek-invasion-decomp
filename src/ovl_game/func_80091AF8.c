#include "common.h"
/** Fx_ResumeShockwaveSounds @ 0x80091AF8 (GAME.OVL) [confirmed]
 * Verified: if 0x80115F90 !=0 restarts twice Snd_Play(0x81,0xF) on handles 0x80115F88/8C; called by
 * Snd_RestartAllLoops (800CB93C).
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

s32 Snd_Play(M2C_UNK, M2C_UNK);                     /* extern */
extern s32 D_80115F88;
extern s32 D_80115F8C;
extern s32 D_80115F90;

void Fx_ResumeShockwaveSounds(void) {
    if (D_80115F90 != 0) {
        D_80115F88 = Snd_Play(0x81, 0xF);
        D_80115F8C = Snd_Play(0x81, 0xF);
    }
}
