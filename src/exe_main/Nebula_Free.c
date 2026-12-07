/** Nebula_Free @ 0x8002E558 (SLUS_009.24) [confirmed]
 * Verified: Mem_Free of buffers 0x8005FA24 and 0x8005D900 if non-null (not zeroed afterwards). Called from
 * Game_Main (OVL 0x8006CFEC).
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

M2C_UNK Mem_Free(s32);                              /* extern */
extern s32 D_8005D900;
extern s32 D_8005FA24;

void Nebula_Free(void) {
    if (D_8005FA24 != 0) {
        Mem_Free(D_8005FA24);
    }
    if (D_8005D900 != 0) {
        Mem_Free(D_8005D900);
    }
}
