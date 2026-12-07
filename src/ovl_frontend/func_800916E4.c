/** MemCardEnd @ 0x800916E4 (FRONTEND.OVL) [guessed]
 * libmcrd: wrapper of Lib_McrdStopCard, between MemCardInit (0x800916B8) and MemCardStart (0x80091704) as in the
 * libmcrd source order.
 */
#include "common.h"

/* identical to CdFlush (matched), with its names changed by decomp.wtf */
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

M2C_UNK Lib_McrdStopCard();                                 /* extern */

void MemCardEnd(void) {
    Lib_McrdStopCard();
}
