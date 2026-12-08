#include "common.h"
/** Borg_FlipShipAndRequestMovie @ 0x800D1F9C (GAME.OVL) [confirmed]
 * Only once (flag 80117144+0x5d4, then zeroed): Math_SubVec3 on ship pos +0x5c4 with 8011872c,
 * Math_RotateMatrixY by 0x800 (180 degrees), DAT_80058dfc=0x1c, dfe=0x13, 80116d94=0x9c4 (2500) and
 * Movie_Request(0x1e2); called only from state 800d2030.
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

M2C_UNK Math_RotateMatrixY(s32, s32, M2C_UNK);      /* extern */
M2C_UNK Math_SubVec3(s32, M2C_UNK *);               /* extern */
M2C_UNK Movie_Request(M2C_UNK);                     /* extern */
extern s16 D_80058DFC;
extern s16 D_80058DFE;
extern s32 D_80116D94;
extern void *D_80117144;
extern M2C_UNK D_8011872C;

void Borg_FlipShipAndRequestMovie(void) {
    s32 temp_a0;

    if (M2C_FIELD(D_80117144, s32 *, 0x5D4) != 0) {
        M2C_FIELD(D_80117144, s32 *, 0x5D4) = 0;
        Math_SubVec3(M2C_FIELD(D_80117144, s32 *, 0x5C4) + 0x14, &D_8011872C);
        temp_a0 = M2C_FIELD(D_80117144, s32 *, 0x5C4) + 0x10C;
        Math_RotateMatrixY(temp_a0, temp_a0, 0x800);
        D_80058DFC = 0x1C;
        D_80058DFE = 0x13;
        D_80116D94 = 0x9C4;
        Movie_Request(0x1E2);
    }
}
