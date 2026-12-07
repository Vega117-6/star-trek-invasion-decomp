/** Snd_RecoverVoices @ 0x800CB9A4 (GAME.OVL) [confirmed]
 * Read: if 0x80058CE4>0 and a voice allocation failed (0x80117034) or the used pool nodes (0x80056C04) >100,
 * does Snd_KeyOffAllVoices + Snd_RestartAllLoops.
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

M2C_UNK Snd_KeyOffAllVoices();                      /* extern */
M2C_UNK Snd_RestartAllLoops();                      /* extern */
extern s32 D_80056C04;
extern s32 D_80058CE4;
extern s32 D_80117034;

void Snd_RecoverVoices(void) {
    if ((D_80058CE4 > 0) && ((D_80117034 != 0) || (D_80056C04 >= 0x65))) {
        Snd_KeyOffAllVoices();
        Snd_RestartAllLoops();
        D_80117034 = 0;
    }
}
