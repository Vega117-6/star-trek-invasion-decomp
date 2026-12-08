#include "common.h"
/** Light_SetColor @ 0x8002A56C (SLUS_009.24) [confirmed]
 * Stores r,g,b in the light table and writes them (<<4) into column param_1 of the colour matrix via
 * ReadColorMatrix/SetColorMatrix.
 */

extern s16 D_8005C490;
extern s16 D_8005C492;
extern s16 D_8005C494;
extern void ReadColorMatrix(s16 *m);
extern void SetColorMatrix(s16 *m);
void Light_SetColor(s32 idx, s32 r, s32 g, s32 b) {
    s16 mtx[16];
    s32 off = idx * 24;

    *(s16 *)((u8 *)&D_8005C490 + off) = r;
    *(s16 *)((u8 *)&D_8005C492 + off) = g;
    *(s16 *)((u8 *)&D_8005C494 + off) = b;

    ReadColorMatrix(mtx);
    mtx[idx] = (r << 12) >> 8;
    mtx[idx + 3] = (g << 12) >> 8;
    mtx[idx + 6] = (b << 12) >> 8;
    SetColorMatrix(mtx);
}
