/** Borg_StopBeamSound @ 0x801052E4 (GAME.OVL) [confirmed]
 * Snd_Stop(801206D8) and zeroes handle and flag 801206DC; only caller Borg_DestroySweepBeams 80106250.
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

M2C_UNK Snd_Stop(s32);                              /* extern */
extern s32 D_801206D8;
extern s32 D_801206DC;

void Borg_StopBeamSound(void) {
    Snd_Stop(D_801206D8);
    D_801206D8 = 0;
    D_801206DC = 0;
}
