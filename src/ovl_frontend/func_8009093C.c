/** Movie_DecodeNextFrame @ 0x8009093C (FRONTEND.OVL) [confirmed]
 * Takes the next video sector (Movie_GetNextFrame), alternates the RL buffer and decodes it with DecDCTvlc, then
 * frees the sector (0x800475E0)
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

M2C_UNK DecDCTvlc(s32, s32);                        /* extern */
s32 Movie_GetNextFrame(void *);                     /* extern */
M2C_UNK StFreeRing(s32);                            /* extern */

void Movie_DecodeNextFrame(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    if (M2C_FIELD(arg0, s32 *, 0x44) == 1) {
        M2C_FIELD(arg0, s32 *, 0x44) = 2;
        return;
    }
    temp_v0 = Movie_GetNextFrame(arg0);
    if (temp_v0 != 0) {
        temp_v0_2 = M2C_FIELD(arg0, s32 *, 0xC) ^ 1;
        M2C_FIELD(arg0, s32 *, 0xC) = temp_v0_2;
        DecDCTvlc(temp_v0, M2C_FIELD(((temp_v0_2 * 4) + arg0), s32 *, 4));
        StFreeRing(temp_v0);
    }
}
