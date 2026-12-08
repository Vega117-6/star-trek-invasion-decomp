#include "common.h"
/** Game_QuitSession @ 0x80029554 (SLUS_009.24) [confirmed]
 * sets the mission exit code 0x8005BD10=7, clears 0x8005BD2C/2E and calls Game_ResetSession; only caller
 * Pad_CheckQuitCombo (GAME 0x80071C3C).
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

M2C_UNK Game_ResetSession();                        /* extern */
extern s32 D_8005BD10;
extern s16 D_8005BD2C;
extern s16 D_8005BD2E;

void Game_QuitSession(void) {
    D_8005BD10 = 7;
    D_8005BD2E = 0;
    D_8005BD2C = 0;
    Game_ResetSession();
}
