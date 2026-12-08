#include "common.h"
/** AudioMenu_Apply @ 0x8007A8E8 (FRONTEND.OVL) [confirmed]
 * Read: copies the three context volumes (+0x10/12/14) into the options block (+0xA effects, +0xC music, +0xE
 * voice).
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

void AudioMenu_Apply(void *arg0, void *arg1) {
    void *temp_v1;

    temp_v1 = M2C_FIELD(arg1, void **, 4);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xA) = (u16) M2C_FIELD(temp_v1, u16 *, 0x10);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xC) = (u16) M2C_FIELD(temp_v1, u16 *, 0x12);
    M2C_FIELD(M2C_FIELD(arg0, void **, 0x10), u16 *, 0xE) = (u16) M2C_FIELD(temp_v1, u16 *, 0x14);
}
