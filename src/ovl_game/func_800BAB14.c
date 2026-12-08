#include "common.h"
/** Beam_MarkPlayerHit @ 0x800BAB14 (GAME.OVL) [confirmed]
 * If the owner +0x14 is player 1 (80115ED4) or player 2 (80115ED8 with 80058DCA==2) sets flag +8 |= 0x2000 and
 * on the second hit sets 80116DA0=1; sole caller Beam_HitTestObjects, twin of Projectile_MarkPlayerHit.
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

extern s16 D_80058DCA;
extern s32 g_PlayerShips;
extern s32 D_80115ED8;
extern s32 D_80116DA0;

void Beam_MarkPlayerHit(void *arg0) {
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s32 *, 0x14);
    if ((temp_v1 == g_PlayerShips) || ((temp_v1 == D_80115ED8) && (D_80058DCA == 2))) {
        if (M2C_FIELD(arg0, s32 *, 8) & 0x2000) {
            D_80116DA0 = 1;
        }
        M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) | 0x2000);
    }
}
