/** Snd_StopAll @ 0x8003E150 (SLUS_009.24) [confirmed]
 * Read: walks the active sound list (0x800697F0) and sets bit 0x10 in +0xE.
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

void Snd_StopAll(void) {
    void *var_v1;

    var_v1 = D_800697F0;
    if (var_v1 != NULL) {
        do {
            M2C_FIELD(var_v1, u16 *, 0xE) = (u16) (M2C_FIELD(var_v1, u16 *, 0xE) | 0x10);
            var_v1 = M2C_FIELD(var_v1, void **, 4);
        } while (var_v1 != NULL);
    }
}
