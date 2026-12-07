/** Movie_SignalStop @ 0x80041F08 (SLUS_009.24) [confirmed]
 * Read: under the critical section, if the current request is type 1 (MOVIE) sets bit 1 in params+0x12 (stop
 * signal). Called from Script_Cmd_StopStream.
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

M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
extern void *D_80056C48;
s32 D_80056C90;

s32 Movie_SignalStop(void) {
    s32 var_s0;
    void *temp_v1;

    EnterCriticalSection();
    var_s0 = 0;
    if ((D_80056C90 != 0) && (D_80056C48 != NULL) && (M2C_FIELD(D_80056C48, u8 *, 8) == 1)) {
        temp_v1 = M2C_FIELD(D_80056C48, void **, 0x10);
        var_s0 = 1;
        M2C_FIELD(temp_v1, u16 *, 0x12) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x12) | 1);
    }
    ExitCriticalSection();
    return var_s0;
}
