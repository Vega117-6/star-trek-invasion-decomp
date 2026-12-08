#include "common.h"
/** Game_RestoreSavedOptions @ 0x800718C4 (GAME.OVL) [confirmed]
 * Clears 0x80059044 and, if the exit code 0x8005bd10 is not 1..3, restores 0x8005bd60/62 from 0x8005906c/6e
 * (saved by Game_ResetGlobals); caller Game_Main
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

extern s16 D_80059044;
extern M2C_UNK D_80059066;
extern u16 D_8005906E;
extern s32 D_8005BD10;
extern u16 D_8005BD60;
extern u16 D_8005BD62;

void Game_RestoreSavedOptions(void) {
    D_80059044 = 0;
    if (((u32) (D_8005BD10 - 2) >= 2U) && (D_8005BD10 != 1)) {
        D_8005BD60 = M2C_FIELD(&D_80059066, u16 *, 6);
        D_8005BD62 = D_8005906E;
    }
}
