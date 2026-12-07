/** Frontend_InitRingTables @ 0x8008DBF4 (FRONTEND.OVL) [confirmed]
 * Read: Frontend_BuildRingTables and sets the work pointers 0x80056B60/0x80056B58 and 0x80056B50=0xD6; called
 * from Frontend_InitMathTables.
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

M2C_UNK Frontend_BuildRingTables();                 /* extern */
extern s32 D_80056B50;
extern M2C_UNK *D_80056B58;
extern M2C_UNK *D_80056B60;
extern M2C_UNK D_80059AD8;
extern M2C_UNK D_8005AB70;

void Frontend_InitRingTables(void) {
    Frontend_BuildRingTables();
    D_80056B60 = &D_80059AD8;
    D_80056B58 = &D_8005AB70;
    D_80056B50 = 0xD6;
}
