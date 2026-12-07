/** StClearRing @ 0x80047380 (SLUS_009.24) [confirmed]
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

M2C_UNK Lib_StClearSlots(M2C_UNK, s32);             /* extern */
extern s32 D_80069AE0;
extern s16 D_80069AE4;
extern s32 D_80069AEC;
extern s32 D_80069AFC;
extern s32 D_80069B04;
extern s32 D_80069B08;
extern s32 D_80069B0C;
extern s32 D_80069B24;

void StClearRing(void) {
    D_80069B0C = 0;
    D_80069B08 = 0;
    D_80069B04 = 0;
    D_80069AFC = 0;
    Lib_StClearSlots(0, D_80069B24);
    D_80069AEC = 0;
    D_80069AE4 = 0;
    D_80069AE0 = 0;
}
