/** Snd_KeyOffWarbleVoices @ 0x800CD1AC (GAME.OVL) [confirmed]
 * Read: if the object 0x80117140 exists stops the 4 voices in 0x8011DD20 with Snd_Stop.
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
extern s32 D_80117140;
extern s32 D_8011DD20;

void Snd_KeyOffWarbleVoices(void) {
    s32 *var_s0;
    s32 temp_a0;
    s32 var_s1;

    if (D_80117140 != 0) {
        var_s1 = 0;
        var_s0 = &D_8011DD20;
        do {
            temp_a0 = *var_s0;
            if (temp_a0 != 0) {
                Snd_Stop(temp_a0);
            }
            var_s1 += 1;
            var_s0 = (s32 *)((u8 *)var_s0 + 4);
        } while (var_s1 < 4);
    }
}
