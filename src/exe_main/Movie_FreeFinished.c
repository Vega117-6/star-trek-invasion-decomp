#include "common.h"
/** Movie_FreeFinished @ 0x80041E80 (SLUS_009.24) [confirmed]
 * Read: if the handle has bit 31, frees the nodes (Pool_Free) and the buffer (Mem_Free) and zeroes 0x80056C90.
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
M2C_UNK Pool_Free(void *);                          /* extern */
void *Pool_FromHandle(s32);                         /* extern */
s32 D_80056C90;

void Movie_FreeFinished(void) {
    s32 temp_a0;
    void *temp_s0;
    void *temp_v0;

    if (D_80056C90 < 0) {
        temp_a0 = D_80056C90 ^ 0x80000000;
        D_80056C90 = temp_a0;
        temp_v0 = Pool_FromHandle(temp_a0);
        temp_s0 = M2C_FIELD(temp_v0, void **, 0x10);
        Pool_Free(M2C_FIELD(temp_s0, void **, 0x18));
        Pool_Free(M2C_FIELD(temp_s0, void **, 0x1C));
        Mem_Free(M2C_FIELD(temp_s0, s32 *, 0x14));
        Pool_Free(temp_s0);
        Pool_Free(temp_v0);
        D_80056C90 = 0;
    }
}
