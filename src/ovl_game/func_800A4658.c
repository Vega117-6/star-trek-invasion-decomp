#include "common.h"
/** Script_Cmd_ClearMessages @ 0x800A4658 (GAME.OVL) [confirmed]
 * Cmd: 1 arg: Msg_Dismiss(arg) (0 = Msg_Reset empties the message queue, !=0 closes only the active message:
 * 0x800667e8=1 if 0x800667ea), then closes with +0x4c the active objects of list 7. 31 uses in 14 files (0 x17,
 * 1 x14).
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

M2C_UNK Msg_Dismiss(s32);                           /* extern */
void *Obj_GetListHead(M2C_UNK);                     /* extern */

s32 Script_Cmd_ClearMessages(s32 arg0, s32 *arg1) {
    void *var_s0;

    Msg_Dismiss(*arg1);
    var_s0 = Obj_GetListHead(7);
    if (var_s0 != NULL) {
        do {
            if (M2C_FIELD(var_s0, s8 *, 0xC) != 0) {
                M2C_FIELD(var_s0, M2C_UNK (**)(void *), 0x4C)(var_s0);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 0x138);
        } while (var_s0 != NULL);
    }
    return 1;
}
