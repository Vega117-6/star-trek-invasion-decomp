#include "common.h"
/** _card_clear @ 0x800438E0 (SLUS_009.24) [confirmed]
 * Read: _new_card() then _card_write(chan,0x3F,0), writes sector 63 like _card_clear of libcard (official name);
 * only caller Lib_McrdAcceptEvent.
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

M2C_UNK _card_write(s32, M2C_UNK, M2C_UNK);         /* extern */
M2C_UNK _new_card();                                /* extern */

void _card_clear(s32 arg0) {
    _new_card();
    _card_write(arg0, 0x3F, 0);
}
