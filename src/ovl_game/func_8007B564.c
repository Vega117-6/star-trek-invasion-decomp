#include "common.h"
/** Weapon_ResumeLoopSounds @ 0x8007B564 (GAME.OVL) [confirmed]
 * Read: for each player (DAT_80058dca) with loop 8005BF48 active (stride 0x1C0) restarts Snd_Play(0xD,0xF); sole
 * caller Snd_RestartAllLoops.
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
extern s16 D_80058DCA;
extern s32 D_8005BF48;

void Weapon_ResumeLoopSounds(void) {
    s32 unused[2];
    s32 *var_s0;
    s32 var_s1;

    var_s1 = 0;
    if (D_80058DCA > 0) {
        var_s0 = &D_8005BF48;
        do {
            if (*var_s0 != 0) {
                *var_s0 = Snd_Play(0xD, 0xF);
            }
            var_s1 += 1;
            var_s0 = (s32 *)((u8 *)var_s0 + 0x1C0);
        } while (var_s1 < D_80058DCA);
    }
}
