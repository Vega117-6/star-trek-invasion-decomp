#include "common.h"
/** Gfx_SetResolution @ 0x80029EF0 (SLUS_009.24) [confirmed]
 * writes width/height into 0x8005C368/0x8005C36C and calls Gfx_Init with the current H 0x8005C370.
 */

extern s16 D_8005C368;
extern s16 D_8005C36C;
extern s16 D_8005C370;
void Gfx_Init(s32, s32, s32);
void Gfx_SetResolution(s32 w, s32 h) {
    D_8005C368 = w;
    D_8005C36C = h;
    Gfx_Init(w, h, D_8005C370);
}
