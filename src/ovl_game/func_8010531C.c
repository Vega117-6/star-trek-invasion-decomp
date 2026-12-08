#include "common.h"
/** Borg_ClearBeamSound @ 0x8010531C (GAME.OVL) [confirmed]
 * Zeroes 801206D8/801206DC without stopping the sound; only caller Snd_InitGameAudio 800CB3A4 (reset at audio
 * init).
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

extern s32 D_801206D8;
extern s32 D_801206DC;

void Borg_ClearBeamSound(void) {
    D_801206D8 = 0;
    D_801206DC = 0;
}
