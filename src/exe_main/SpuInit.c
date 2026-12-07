/** SpuInit @ 0x8004E420 (SLUS_009.24) [guessed]
 * Was SsUtReverbOff from the automatic signature; exe_hi: SPU init body (calls _SpuInit), see
 * docs/mapping/exe_hi.md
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

M2C_UNK _SpuInit(M2C_UNK);                          /* extern */

void SpuInit(void) {
    _SpuInit(0);
}
