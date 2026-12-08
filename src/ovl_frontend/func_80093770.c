#include "common.h"
/** Lib_McrdTestSwEvents @ 0x80093770 (FRONTEND.OVL) [confirmed]
 * libmcrd internal: mask of the 4 software event flags, without waiting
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

extern s32 D_800AFC90;
extern s32 D_800AFC94;
extern s32 D_800AFC98;
extern s32 D_800AFC9C;

s32 Lib_McrdTestSwEvents(void) {
    return D_800AFC90 + (D_800AFC94 * 2) + (D_800AFC98 * 4) + (D_800AFC9C * 8);
}
