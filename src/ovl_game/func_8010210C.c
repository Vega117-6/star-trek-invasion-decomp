/** Boss_CaptureInNet @ 0x8010210C (GAME.OVL) [confirmed]
 * net+4=0x1D4C, net+8=3 (capture state), net+0xA=0, 8011FC98=1, 80058E00=1 and Player_DisableLockMode if the
 * player has +0x104 bit 0x10000; called from Boss_UpdateEnergyNet (states 0 and 2).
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

M2C_UNK Player_DisableLockMode(s16);                /* extern */
extern s16 D_80058DCC;
extern M2C_UNK D_80058DFE;
extern void *g_PlayerShips;
extern s8 D_8011FC98;

void Boss_CaptureInNet(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0x1D4C;
    D_8011FC98 = 1;
    M2C_FIELD(arg0, s16 *, 0xA) = 0;
    M2C_FIELD(&D_80058DFE, s16 *, 2) = 1;
    M2C_FIELD(arg0, s8 *, 8) = 3;
    if (M2C_FIELD(g_PlayerShips, s32 *, 0x104) & 0x10000) {
        Player_DisableLockMode(D_80058DCC);
    }
}
