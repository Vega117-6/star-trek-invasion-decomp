/** Stars_RandomizeColors @ 0x8003BFF4 (SLUS_009.24) [confirmed]
 * Verified: for each of the 0x80056A98 stars (array 0x80056BE0, stride 0x14) picks with Math_RandRange(0,
 * p1+p3+p5+p7): random grey 0x1E..200 (weight param_1), colour param_2 (weight param_3), colour param_4 (weight
 * param_5), colour param_6 (weight param_7); adds to each channel noise of +-1/4 (Math_RandRange(-c>>2, ..)),
 * clamps to 0..255 and writes the colour with 0x6A000000 (semi-transparent TILE_1) into +8. Called only by
 * script Script_Cmd_Call8003BFF4 (GAME 0x800A3A68).
 */
#include "common.h"

s32 Math_RandRange(s32, s32);
s32 D_80056A98;
struct StarEntry *D_80056BE0;

typedef struct StarEntry {
    s32 pad0;
    s32 pad4;
    u32 color;
    s32 padC;
    s32 pad10;
} StarEntry;

void Stars_RandomizeColors(s32 wWhite, s32 colA, s32 wA, s32 colB, s32 wB, s32 colC, s32 wC) {
    s32 i;
    s32 r, g, b;
    s32 roll;
    s32 col;
    s32 d;
    s32 total;

    total = wWhite + wA + wB + wC;
    for (i = 0; i < D_80056A98; i++) {
        roll = Math_RandRange(0, total);
        if (roll < wWhite) {
            col = Math_RandRange(0x1E, 0xC8);
            col = col + (col << 8) + (col << 16);
        } else {
            roll -= wWhite;
            if (roll < wA) {
                col = colA;
            } else {
                roll -= wA;
                if (roll < wB) {
                    col = colB;
                } else {
                    col = colC;
                }
            }
        }
        r = col & 0xFF;
        r += Math_RandRange(-(r >> 2), r >> 2);
        if (r < 0) { r = 0; roll = 0; }
        if (r > 0xFF) r = 0xFF;
        d = col & 0xFF00;
        g = d >> 8;
        g += Math_RandRange(-(d >> 10), d >> 10);
        if (g < 0) { g = 0; roll = 0; }
        if (g > 0xFF) g = 0xFF;
        d = 0xFF0000;
        d &= col;
        b = d >> 16;
        b += Math_RandRange(-(d >> 18), d >> 18);
        if (b < 0) { b = 0; roll = 0; }
        if (b > 0xFF) b = 0xFF;
        D_80056BE0[i].color = r + (g << 8) + (b << 16) + 0x6A000000;
    }
}
