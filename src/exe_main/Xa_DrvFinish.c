#include "common.h"
/** Xa_DrvFinish @ 0x80041C88 (SLUS_009.24) [confirmed]
 * Pointer to +0x14 of the ADPCM driver struct 0x8004FAA8: zeroes +0xA and 0x80056C5C, Xa_UpdateFade and
 * Xa_OnEnd.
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

M2C_UNK Xa_OnEnd(void *);                           /* extern */
M2C_UNK Xa_UpdateFade();                            /* extern */
extern s32 D_80056C5C;

void Xa_DrvFinish(void *arg0) {
    M2C_FIELD(arg0, s8 *, 0xA) = 0;
    D_80056C5C = 0;
    Xa_UpdateFade();
    Xa_OnEnd(arg0);
}
