/** Stars_Draw @ 0x8003BEE8 (SLUS_009.24) [confirmed]
 * Verified: if 0x80056A9C!=0 reads free space with Gfx_GetPrimBufferFree: if > 0x80056BEA (dust budget) calls
 * Stars_DrawDust; if space minus dust budget > 0x80056BE8 (star budget) zeroes translation, sets
 * SetRotMatrix/SetTransMatrix(0x8005B400), fills the 16x16-byte cache (0x40 words) at 0x80066DC8 with 0xFFFFFFFF
 * and calls Fx_DrawStarfield(0x8001DE24) with the array 0x80056BE0, OT list = OT+0x3064 (fixed slot, farthest)
 * and star count (capped at 0x104 if 0x80058DF8!=0). The primitives are semi-transparent TILE_1 code 0x6A (tag
 * len 2, 3 words), 1 pixel (types 2/3 become crosses of 5/9 points, per Fx_DrawStarfield); positions from the
 * GTE (gte_rtps). Called from Game_Main and Game_PauseMenu.
 */
#include "common.h"

extern void Stars_DrawDust(void);
extern s32 Gfx_GetPrimBufferFree(void);
extern void SetRotMatrix(s32 *m);
extern void SetTransMatrix(s32 *m);
extern void Fx_DrawStarfield(s32 a, s32 b, s16 c);
s32 D_80056A98;
s32 D_80056A9C;
s32 D_80056BE0;
s16 D_80056BE8;
s16 D_80056BEA;
extern s16 D_80058DF8;
extern s32 D_80066DC8[];
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 D_80056B1C;

void Stars_Draw(void) {
    s32 primFree;
    s16 i;
    s32 *rot;
    s32 *p;
    s32 *base;
    u16 starCount;

    if (D_80056A9C != 0) {
        primFree = Gfx_GetPrimBufferFree();
        if (D_80056BEA < primFree) {
            Stars_DrawDust();
        }
        primFree -= D_80056BEA;
        if (D_80056BE8 < primFree) {
            base = D_8005B414;
            base[0] = 0;
            rot = (s32 *)((u8 *)base - 0x14);
            D_8005B418 = 0;
            D_8005B41C = 0;
            SetRotMatrix(rot);
            SetTransMatrix(rot);
            p = D_80066DC8;
            i = 0;
            do {
                *p = -1;
                i = i + 1;
                p = (s32 *)((u8 *)p + 4);
            } while (i < 0x40);
            if (D_80058DF8 != 0 && D_80056A98 >= 0x105) {
                starCount = 0x104;
            } else {
                starCount = *(u16 *)&D_80056A98;
            }
            Fx_DrawStarfield(D_80056BE0, D_80056B1C + 0x3064, (s16) starCount);
        }
    }
}
