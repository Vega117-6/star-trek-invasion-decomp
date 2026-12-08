#include "common.h"
/** Beam_RestartSounds @ 0x800E5990 (GAME.OVL) [confirmed]
 * For each active node with owner +0x14 and sound +0xD8 != 0 calls Snd_PlayAtPosition(node+0x70, +0xDC) again
 * and saves the handle in +0xD8; only caller Snd_RestartAllLoops.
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

s32 Snd_PlayAtPosition(void *, s32);                /* extern */
extern void *D_8011E464;

void Beam_RestartSounds(void) {
    void *var_s0;

    var_s0 = D_8011E464;
    if (var_s0 != NULL) {
        do {
            if ((M2C_FIELD(var_s0, s32 *, 0) != 0) && (M2C_FIELD(var_s0, s32 *, 0x14) != 0) && (M2C_FIELD(var_s0, s32 *, 0xD8) != 0)) {
                M2C_FIELD(var_s0, s32 *, 0xD8) = Snd_PlayAtPosition(var_s0 + 0x70, M2C_FIELD(var_s0, s32 *, 0xDC));
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0xF4);
        } while (var_s0 != NULL);
    }
}
