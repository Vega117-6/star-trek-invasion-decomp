#include "common.h"
/** DrawSyncCallback @ 0x80011280 (SLUS_009.24) [confirmed]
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

extern M2C_UNK D_80010190;
extern M2C_UNK (*D_80013F98)(M2C_UNK *, s32);
extern u8 D_80013F9E;
extern s32 D_80013FA8;

s32 DrawSyncCallback(s32 arg0) {
    s32 temp_v0;

    if ((u8) D_80013F9E >= 2U) {
        D_80013F98(&D_80010190, arg0);
    }
    temp_v0 = D_80013FA8;
    D_80013FA8 = arg0;
    return temp_v0;
}
