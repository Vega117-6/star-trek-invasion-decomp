/** Script_Cmd_KillPlayerProjectiles @ 0x800A4DF0 (GAME.OVL) [confirmed]
 * Cmd: 0 args: if the frame counter 0x800569bc!=0 walks the projectile list 0x8011a1e4 (next +0x68) and
 * Proj_Kill for active ones whose owner (+0xc) has the ship +0x1c equal to the player's 0x80115ed4. 2 uses
 * MISS1.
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

M2C_UNK Proj_Kill(void *);                          /* extern */
extern void *D_8011A1E4;
extern s32 g_FrameCounter;
extern s32 g_PlayerShips;

s32 Script_Cmd_KillPlayerProjectiles(void) {
    void *temp_v0;
    void *var_s0;

    if (g_FrameCounter != 0) {
        var_s0 = D_8011A1E4;
        if (var_s0 != NULL) {
            do {
                if (M2C_FIELD(var_s0, u8 *, 0) != 0) {
                    temp_v0 = M2C_FIELD(var_s0, void **, 0xC);
                    if ((temp_v0 != NULL) && (M2C_FIELD(temp_v0, s32 *, 0x1C) == g_PlayerShips)) {
                        Proj_Kill(var_s0);
                    }
                }
                var_s0 = M2C_FIELD(var_s0, void **, 0x68);
            } while (var_s0 != NULL);
        }
    }
    return 1;
}
