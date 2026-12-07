/** Snd_UnlinkActive @ 0x8003F0F8 (SLUS_009.24) [confirmed]
 * Read: removes a sound from the active list 0x800697F0/F4 and returns the next one.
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

extern void *D_800697F0;
extern void *D_800697F4;

void *Snd_UnlinkActive(void *arg0) {
    void *temp_v0;
    void *temp_v1;

    temp_v0 = M2C_FIELD(arg0, void **, 8);
    temp_v1 = M2C_FIELD(arg0, void **, 4);
    if (temp_v0 == NULL) {
        D_800697F0 = temp_v1;
    } else {
        M2C_FIELD(temp_v0, void **, 4) = temp_v1;
    }
    if (temp_v1 == NULL) {
        D_800697F4 = M2C_FIELD(arg0, void **, 8);
    } else {
        M2C_FIELD(temp_v1, void **, 8) = (void *) M2C_FIELD(arg0, void **, 8);
    }
    return temp_v1;
}
