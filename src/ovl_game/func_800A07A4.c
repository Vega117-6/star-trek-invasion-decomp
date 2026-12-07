/** Script_Cmd_MissionFail @ 0x800A07A4 (GAME.OVL) [confirmed]
 * Command 6 (1 arg): arg0 ? Mission_Fail(5) : Mission_Fail(4) (0 x54 uses, 1 x9: total 64/29 files); first
 * unpauses and closes the countdown 80058cb8. Does nothing if 80058dce (mission over) is already set. Outcome
 * codes in docs/missions.md 4.1.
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

M2C_UNK Game_ClearPaused();                         /* extern */
M2C_UNK Mission_Fail(M2C_UNK);                      /* extern */
extern void *D_80058CB8;
extern s16 D_80058DCA;
extern s16 D_80058DCE;
extern s16 D_80058DDA;
extern s16 D_80058E14;
extern s16 g_TurretMode;

s32 Script_Cmd_MissionFail(s32 arg0, s32 *arg1) {
    M2C_UNK var_a0;
    s32 temp_s0;

    temp_s0 = *arg1;
    if ((D_80058E14 == 0) || (D_80058DCA != 1) || (g_TurretMode != 0)) {
        if (D_80058DDA != 0) {
            Game_ClearPaused();
        }
        if (D_80058CB8 != NULL) {
            M2C_FIELD(D_80058CB8, M2C_UNK (**)(void *), 0x4C)(D_80058CB8);
        }
        if (D_80058DCE == 0) {
            var_a0 = 5;
            if (temp_s0 == 0) {
                var_a0 = 4;
            }
            Mission_Fail(var_a0);
        }
    }
    return 1;
}
