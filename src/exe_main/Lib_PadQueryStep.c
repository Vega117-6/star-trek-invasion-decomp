#include "common.h"
/** Lib_PadQueryStep @ 0x8004BDEC (SLUS_009.24) [confirmed]
 * Read: depending on step +0x46 (2,3,4) calls Lib_PadCmd45, Lib_PadCmd4C or Lib_PadCmd47; called by
 * Lib_PadPrepareCmd.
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

M2C_UNK Lib_PadCmd45(void *);                             /* extern */
M2C_UNK Lib_PadCmd47(void *, u8);                           /* extern */
M2C_UNK Lib_PadCmd4C(void *, u8);                           /* extern */

void Lib_PadQueryStep(void *arg0) {
    u8 temp_v1;

    temp_v1 = M2C_FIELD(arg0, u8 *, 0x46);
    switch (temp_v1) {                              /* irregular */
    case 2:
        Lib_PadCmd45(arg0);
        return;
    case 3:
        Lib_PadCmd4C(arg0, M2C_FIELD(arg0, u8 *, 0xE4));
        return;
    case 4:
        Lib_PadCmd47(arg0, M2C_FIELD(arg0, u8 *, 0x47));
        return;
    }
}
