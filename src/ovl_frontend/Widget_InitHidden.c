#include "common.h"
/** Widget_InitHidden @ 0x80083BB0 (FRONTEND.OVL) [confirmed]
 * Read: sets bit 2 (hidden) in the flag +4 of the widget object; init of widgets 119..122 and 390..395.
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

void Widget_InitHidden(s32 arg0, s32 arg1, void *arg2) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg2, void **, 0xC);
    M2C_FIELD(temp_v1, u16 *, 4) = (u16) (M2C_FIELD(temp_v1, u16 *, 4) | 2);
}
