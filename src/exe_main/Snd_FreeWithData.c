/** Snd_FreeWithData @ 0x8003F774 (SLUS_009.24) [confirmed]
 * Entries 1 and 2 of table 0x8004FA5C: Snd_UnlinkActive, Pool_FreeNoLock of the data node +0x1C and then of the
 * sound.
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

M2C_UNK Pool_FreeNoLock(void *);                    /* extern */
s32 Snd_UnlinkActive();                             /* extern */

s32 Snd_FreeWithData(void *arg0) {
    s32 temp_s1;

    temp_s1 = Snd_UnlinkActive();
    Pool_FreeNoLock(M2C_FIELD(arg0, void **, 0x1C));
    Pool_FreeNoLock(arg0);
    return temp_s1;
}
