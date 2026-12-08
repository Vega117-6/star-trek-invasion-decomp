#include "common.h"
/** Script_Cmd_SetNebulaFrame @ 0x800A35E8 (GAME.OVL) [confirmed]
 * Cmd 70, 1 arg: a0=-1 -> 0x8005fa86=1; otherwise 0x8005fa86=0, 0x8005fa84=(a0!=0) and, if a0<0x8005fa28, frame
 * 0x8005fa2a=a0. Read by 0x8002e398/e998/fb08. 8 uses in 5 DSMs (0/1).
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

extern s16 D_8005FA28;
extern s16 D_8005FA2A;
extern s16 D_8005FA84;
extern s16 D_8005FA86;

s32 Script_Cmd_SetNebulaFrame(s32 arg0, s32 *arg1) {
    s32 temp_a1;

    temp_a1 = *arg1;
    if (temp_a1 == -1) {
        D_8005FA86 = 1;
    } else {
        D_8005FA86 = 0;
        if (temp_a1 == 0) {
            D_8005FA84 = 0;
        } else {
            D_8005FA84 = 1;
        }
        if (temp_a1 < D_8005FA28) {
            D_8005FA2A = (s16) temp_a1;
        }
    }
    return 1;
}
