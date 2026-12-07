/** StoreImage @ 0x800116A0 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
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

M2C_UNK checkRECT(M2C_UNK *, s32);                  /* extern */
extern M2C_UNK D_80010210;
extern void *D_80013F94;

void StoreImage(s32 arg0, M2C_UNK arg1) {
    checkRECT(&D_80010210, arg0);
    M2C_FIELD(D_80013F94, M2C_UNK (**)(s32, s32, M2C_UNK, M2C_UNK), 8)(M2C_FIELD(D_80013F94, s32 *, 0x1C), arg0, 8, arg1);
}
