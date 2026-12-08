#include "common.h"
/** Nebula_LoadColors @ 0x8002E808 (SLUS_009.24) [confirmed]
 * Verified: reads 32x32 24-bit pixels from file+0x12 (18-byte TGA header), packing B<<16|G<<8|R (TGA BGR = PSX
 * RGB order) into param_2[row*32+col]. Row 31 is also copied as row 32 (piVar3[0x20]) to close the sphere. For
 * each quad (4 corners, column wrap &0x1F) writes at param_2+0x1080+index a flag: 0 if all 4 colours are zero, 1
 * otherwise. Updates 0x8005FA4C (first non-black quad row) and 0x8005FA4E (last one). Callers:
 * Nebula_LoadSingle/Frames/Blended, Sky_Init (loading-screen sky), StarMap_BuildSphere (OVL_FE).
 */

extern s16 D_8005FA4C[];
extern s16 D_8005FA4E[];

void Nebula_LoadColors(u8 *src, u8 *out) {
    s16 count = 0;
    s16 lastRow = 0;
    u8 *rgb;
    s32 row;
    s32 col;
    s32 k;
    s32 next;

    rgb = src;
    rgb += 0x12;
    k = 0;

    for (row = 0; row < 32; row++) {
        for (col = 0; col < 32; col++) {
            s32 color = rgb[2] + (rgb[1] << 8) + (rgb[0] << 16);

            ((s32 *)out)[k] = color;
            if (row == 31) {
                ((s32 *)out)[k + 32] = color;
            }
            k++;
            rgb += 3;
        }
    }

    k = 0;
    for (row = 0; row < 32; row++) {
        next = (row + 1) * 32;
        for (col = 0; col < 32; col++) {
            s32 i0 = col + (row << 5);
            s32 i1 = ((col + 1) & 31) + (row << 5);
            s32 i2 = col + next;
            s32 right = ((col + 1) & 31) + next;

            if (((s32 *)out)[i0] != 0 || ((s32 *)out)[i1] != 0 ||
                ((s32 *)out)[i2] != 0 || ((s32 *)out)[right] != 0) {
                out[k + 0x1080] = 1;
                count++;
                lastRow = row;
            } else {
                out[k + 0x1080] = 0;
            }
            k++;
        }
        if (count != 0 && row < D_8005FA4C[0]) {
            D_8005FA4C[0] = row;
        }
    }
    if (D_8005FA4E[0] < lastRow) {
        D_8005FA4E[0] = lastRow;
    }
}
