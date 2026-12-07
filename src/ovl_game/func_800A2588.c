/** Script_Cmd_StartCountdown @ 0x800A2588 (GAME.OVL) [confirmed]
 * Cmd 40, 2 args: only if 0x80058e14==0 and 0x80058dce==0: a0=0 closes 0x80058cb8 (callback +0x4c), otherwise
 * Mission_StartCountdown(a0*30) and with a1!=0 Voice_Queue(0x8F2). 73 uses in 17 DSMs (a0=0 x31; a1=1 x49).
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

M2C_UNK Mission_StartCountdown(s32);                /* extern */
M2C_UNK Voice_Queue(M2C_UNK);                       /* extern */
extern void *D_80058CB8;
extern s16 D_80058DCE;
extern s16 D_80058E14;

s32 Script_Cmd_StartCountdown(s32 arg0, void *arg1) {
    s32 temp_s0;
    s32 temp_v1;

    temp_v1 = M2C_FIELD(arg1, s32 *, 0);
    temp_s0 = M2C_FIELD(arg1, s32 *, 4);
    if (D_80058E14 == 0) {
        if (D_80058DCE == 0) {
            if (temp_v1 != 0) {
                Mission_StartCountdown(temp_v1 * 0x1E);
                if (temp_s0 != 0) {
                    Voice_Queue(0x8F2);
                    return 1;
                }
                /* Duplicate return node #8. Try simplifying control flow for better match */
                return 1;
            }
            if (D_80058CB8 != NULL) {
                M2C_FIELD(D_80058CB8, M2C_UNK (**)(void *), 0x4C)(D_80058CB8);
                D_80058CB8 = NULL;
            }
            /* Duplicate return node #8. Try simplifying control flow for better match */
            return 1;
        }
        /* Duplicate return node #8. Try simplifying control flow for better match */
        return 1;
    }
    return 1;
}
