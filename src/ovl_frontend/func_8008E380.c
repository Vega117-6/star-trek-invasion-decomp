/** Frontend_InitMathTables @ 0x8008E380 (FRONTEND.OVL) [confirmed]
 * Called first from Frontend_Main: runs Frontend_BuildDirectionTables, Frontend_BuildSphereTables and
 * Frontend_InitRingTables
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

M2C_UNK Frontend_BuildDirectionTables();            /* extern */
M2C_UNK Frontend_BuildSphereTables();               /* extern */
M2C_UNK Frontend_InitRingTables();                  /* extern */

void Frontend_InitMathTables(void) {
    Frontend_BuildDirectionTables();
    Frontend_BuildSphereTables();
    Frontend_InitRingTables();
}
