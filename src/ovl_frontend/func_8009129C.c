#include "common.h"
/** MDEC_status @ 0x8009129C (FRONTEND.OVL) [confirmed]
 * PsyQ libpress: returns MDEC_REG1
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

extern M2C_UNK Mission_UpdateResultsScreen;

s32 MDEC_status(void) {
    return *M2C_FIELD(&Mission_UpdateResultsScreen, s32 **, 0xF54);
}
