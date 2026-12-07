/** Snd_VoiceFreeUnlink @ 0x8003F090 (SLUS_009.24) [confirmed]
 * Read: removes a descriptor from the free list, updating head/tail.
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

extern void *D_800697F8;
extern void *D_800697FC;

void Snd_VoiceFreeUnlink(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = M2C_FIELD(arg0, void **, 8);
    if (temp_v1 == NULL) {
        D_800697F8 = M2C_FIELD(arg0, void **, 0xC);
    } else {
        M2C_FIELD(temp_v1, void **, 0xC) = (void *) M2C_FIELD(arg0, void **, 0xC);
    }
    temp_v1_2 = M2C_FIELD(arg0, void **, 0xC);
    if (temp_v1_2 == NULL) {
        D_800697FC = M2C_FIELD(arg0, void **, 8);
        return;
    }
    M2C_FIELD(temp_v1_2, void **, 8) = (void *) M2C_FIELD(arg0, void **, 8);
}
