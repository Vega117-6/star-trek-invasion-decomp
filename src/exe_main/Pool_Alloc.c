/** Pool_Alloc @ 0x8003C2F0 (SLUS_009.24) [confirmed]
 * Pops the head of the free list 0x80056C08 in a critical section, increments 0x80056C04 and writes the tag
 * (parameter) at +2; returns 0 if empty.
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

M2C_UNK EnterCriticalSection();                     /* extern */
M2C_UNK ExitCriticalSection();                      /* extern */
s32 D_80056C00;
s32 D_80056C04;
void *D_80056C08;

void *Pool_Alloc(s16 arg0) {
    void *temp_s0;
    void *temp_v0;

    EnterCriticalSection();
    temp_s0 = D_80056C08;
    if (temp_s0 == NULL) {
        ExitCriticalSection();
        return NULL;
    }
    temp_v0 = M2C_FIELD(temp_s0, void **, 4);
    D_80056C08 = temp_v0;
    if (temp_v0 == NULL) {
        D_80056C00 = 0;
    }
    D_80056C04 += 1;
    ExitCriticalSection();
    M2C_FIELD(temp_s0, s16 *, 2) = arg0;
    return temp_s0;
}
