/** Lib_McrdConvertResult @ 0x80092EF4 (FRONTEND.OVL) [confirmed]
 * Read: 0->0, 1->2, 2->1, 4->3, otherwise code|0x8000; converts an event to a McErr code; used by
 * MemCardFormat/GetDirentry and the callbacks.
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

s32 Lib_McrdConvertResult(s32 arg0) {
    s32 var_v1;

    var_v1 = 0;
    if (arg0 != 1) {
        if (arg0 < 2) {
            if (arg0 != 0) {
                var_v1 = arg0 | 0x8000;
            }
        } else {
            var_v1 = 1;
            if (arg0 != 2) {
                var_v1 = arg0 | 0x8000;
                if (arg0 == 4) {
                    var_v1 = 3;
                }
            }
        }
    } else {
        var_v1 = 2;
    }
    return var_v1;
}
