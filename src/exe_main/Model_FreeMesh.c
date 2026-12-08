#include "common.h"
/** Model_FreeMesh @ 0x8002AA64 (SLUS_009.24) [confirmed]
 * Frees a mesh (element of 0x30 in the slot): block +0x28 (with its sub-block at +4) and collision +0x2C
 * (Trk_FreeColl), zeroing the pointers. Only caller: Model_FreeSlot.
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

M2C_UNK Mem_Free(void *);                           /* extern */
M2C_UNK Trk_FreeColl(s32);                          /* extern */

void Model_FreeMesh(void *arg0) {
    s32 temp_a0;

    Mem_Free(M2C_FIELD(M2C_FIELD(arg0, void **, 0x28), void **, 4));
    Mem_Free(M2C_FIELD(arg0, void **, 0x28));
    temp_a0 = M2C_FIELD(arg0, s32 *, 0x2C);
    M2C_FIELD(arg0, void **, 0x28) = NULL;
    if (temp_a0 != 0) {
        Trk_FreeColl(temp_a0);
        M2C_FIELD(arg0, s32 *, 0x2C) = 0;
    }
}
