/** Res_FindByName @ 0x8002E2C8 (SLUS_009.24) [confirmed]
 * strcmp over 0x209 names; sprintf 'Cant find file: %s' if missing; returns the index.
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

M2C_UNK Str_ToUpper();                              /* extern */
M2C_UNK sprintf(M2C_UNK *, M2C_UNK *, s32);         /* extern */
s32 strcmp(s32, s32);                               /* extern */
extern M2C_UNK D_80017E74;
extern s32 D_8004E8D0;
extern M2C_UNK D_8005BBE8;

s32 Res_FindByName(s32 arg0) {
    s32 *var_s1;
    s32 var_s0;

    Str_ToUpper();
    var_s0 = 0;
    var_s1 = &D_8004E8D0;
loop_1:
    if (strcmp(*var_s1, arg0) != 0) {
        var_s0 += 1;
        var_s1 = (s32 *)((u8 *)var_s1 + 4);
        if (var_s0 >= 0x209) {
            sprintf(&D_8005BBE8, &D_80017E74, arg0);
        }
        goto loop_1;
    }
    return var_s0;
}
