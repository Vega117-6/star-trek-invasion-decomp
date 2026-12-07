/** Ship_DrawWarpStretchModel @ 0x8008B40C (GAME.OVL) [confirmed]
 * Read: copies matrix, stretches columns like 8008b208 but draws with Model_DrawAt(+0x160,pos +0x14,copied
 * matrix,-2,...).
 */
#include "common.h"

extern void Math_CopyMatrixRot(void *, void *);
extern void Model_DrawAt(s32, void *, void *, s32, s32, s32, s32);

void Ship_DrawWarpStretchModel(void *arg0) {
    s16 mat[9];
    s32 unused[2];

    Math_CopyMatrixRot((u8 *)arg0 + 0x10C, mat);
    mat[2] += (mat[2] * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    mat[5] += (mat[5] * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    mat[8] += (mat[8] * *(s32 *)((u8 *)arg0 + 0x54)) >> 12;
    Model_DrawAt(*(s16 *)((u8 *)arg0 + 0x160), (u8 *)arg0 + 0x14, mat, -2, 0, 0, 0);
}
