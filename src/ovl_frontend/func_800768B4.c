/** Frontend_WaitPadsReady @ 0x800768B4 (FRONTEND.OVL) [confirmed]
 * Read: for ports 0x10 and 0 calls PadSetMainMode(port,1,2) up to 10 times with VSync(0) until it succeeds;
 * called from Frontend_Main.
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

s32 PadSetMainMode(M2C_UNK, M2C_UNK, M2C_UNK);      /* extern */
M2C_UNK VSync(M2C_UNK);                             /* extern */

void Frontend_WaitPadsReady(void) {
    s32 var_s0;
    s32 var_s0_2;

    var_s0 = 0;
loop_1:
    if ((PadSetMainMode(0x10, 1, 2) == 0) && (var_s0 < 0xA)) {
        VSync(0);
        var_s0 += 1;
        goto loop_1;
    }
    var_s0_2 = 0;
loop_5:
    if ((PadSetMainMode(0, 1, 2) == 0) && (var_s0_2 < 0xA)) {
        VSync(0);
        var_s0_2 += 1;
        goto loop_5;
    }
}
