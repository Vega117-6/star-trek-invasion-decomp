#include "common.h"
/** Stub_FileRead @ 0x8002E264 (SLUS_009.24) [confirmed]
 * The body only returns 0 (one-instruction decompile). Only caller: Text_ParseMissionTextFile. Host file read
 * disabled (hypothesis).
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

s32 Stub_FileRead(void) {
    return 0;
}
