#include "common.h"
/** Mission_FailFriendlyFire @ 0x800B8A34 (GAME.OVL) [confirmed]
 * (guilty ship, text variant 0/1 from class +0x2d in {2,5}): sets 0x80058dce=1, 0x80058e06=1, 0x8011d8fa=1,
 * stops the movie, creates an object with Mission_UpdateFriendlyFireMessage (+0x54 variant, +0x58 players, +0x5c
 * 0 if the guilty one is player 0) and 0x80058dca=1.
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

M2C_UNK Game_StopMovie();                           /* extern */
void *Obj_Create(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
extern s16 D_80058DCA;
extern s16 D_80058DCE;
extern s16 D_80058E06;
extern s16 D_8011D8FA;
extern M2C_UNK Mission_UpdateFriendlyFireMessage;
extern s32 g_PlayerShips;

void Mission_FailFriendlyFire(void *arg0, s32 arg1) {
    void *temp_v0;

    D_80058DCE = 1;
    D_80058E06 = 1;
    D_8011D8FA = 1;
    Game_StopMovie();
    temp_v0 = Obj_Create(0, 0, 0, 0, 1);
    M2C_FIELD(temp_v0, M2C_UNK **, 0x48) = &Mission_UpdateFriendlyFireMessage;
    M2C_FIELD(temp_v0, s32 *, 0xB8) = 0;
    M2C_FIELD(temp_v0, s8 *, 0x166) = 0;
    M2C_FIELD(temp_v0, s32 *, 0x54) = arg1;
    M2C_FIELD(temp_v0, u8 *, 0xD) = (u8) M2C_FIELD(arg0, u8 *, 0xD);
    M2C_FIELD(temp_v0, s32 *, 0xD0) = (s32) g_PlayerShips;
    M2C_FIELD(temp_v0, s32 *, 0x58) = (s32) D_80058DCA;
    if (arg0 == g_PlayerShips) {
        M2C_FIELD(temp_v0, s32 *, 0x5C) = 0;
    } else {
        M2C_FIELD(temp_v0, s32 *, 0x5C) = 1;
    }
    D_80058DCA = 1;
}
