#include "common.h"
/** Model_FreeTextureTables @ 0x8002E350 (SLUS_009.24) [confirmed]
 * If the pointers 0x800569E0 and 0x800569E4 are non-null, frees them with Mem_Free and zeroes them. Called from
 * Model_FreeAll and Game_Main.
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

M2C_UNK Mem_Free(s32);                              /* extern */
s32 D_800569E0;
s32 D_800569E4;

void Model_FreeTextureTables(void) {
    if (D_800569E0 != 0) {
        Mem_Free(D_800569E0);
        D_800569E0 = 0;
    }
    if (D_800569E4 != 0) {
        Mem_Free(D_800569E4);
        D_800569E4 = 0;
    }
}
