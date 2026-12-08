#include "common.h"
/** Borg_ResumeBeamSound @ 0x80105274 (GAME.OVL) [confirmed]
 * If 801206dc is on it re-launches Snd_Play(0xbd,0xf) saving the handle in 801206d8; 801206dc is set to 1/0 by
 * 801052ac/801052e4/8010531c; called from Snd_RestartAllLoops 800cb93c.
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
extern s32 D_801206D8;
extern s32 D_801206DC;

void Borg_ResumeBeamSound(void) {
    if (D_801206DC != 0) {
        D_801206D8 = Snd_Play(0xBD, 0xF);
    }
}
