#include "common.h"
/** DrawOTag @ 0x80011978 (SLUS_009.24) [confirmed]
 * PsyQ signature (ghidra_psx_ldr)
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

extern M2C_UNK D_80010258;
extern void *D_80013F94;
extern M2C_UNK (*D_80013F98)(M2C_UNK *, s32);
extern u8 D_80013F9E;

void DrawOTag(s32 arg0) {
    if ((u8) D_80013F9E >= 2U) {
        D_80013F98(&D_80010258, arg0);
    }
    M2C_FIELD(D_80013F94, M2C_UNK (**)(s32, s32, M2C_UNK, M2C_UNK), 8)(M2C_FIELD(D_80013F94, s32 *, 0x18), arg0, 0, 0);
}
