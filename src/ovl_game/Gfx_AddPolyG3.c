#include "common.h"
/** Gfx_AddPolyG3 @ 0x80103DAC (GAME.OVL) [confirmed]
 * Fills a POLY_G3 (code 0x30, 0x32 if semi-transparent) in the primitive buffer 0x80056B18 with 3 colors and 3
 * xy and adds it to the OT with x01d06c.
 */

typedef struct PolyG3 {
    u32 link;               /* 0x00, the tag is not written here */
    u32 word04;             /* 0x04 */
    u16 v0x;                /* 0x08 */
    u16 v0y;                /* 0x0A */
    u32 word0C;             /* 0x0C */
    u16 v1x;                /* 0x10 */
    u16 v1y;                /* 0x12 */
    u32 word14;             /* 0x14 */
    u16 v2x;                /* 0x18 */
    u16 v2y;                /* 0x1A */
} PolyG3;

extern u8 *D_80056B18;
extern void Gfx_AddPrimByDepth(s32 depth, void *prim);

void Gfx_AddPolyG3(u32 *words, u16 *p0, u16 *p1, u16 *p2, s32 flag, s32 depth) {
    PolyG3 *prim;

    if (depth >= 0) {
        prim = (PolyG3 *)D_80056B18;
        prim->v0x = p0[0];
        prim->v0y = p0[1];
        prim->v1x = p1[0];
        prim->v1y = p1[1];
        prim->v2x = p2[0];
        prim->v2y = p2[1];
        D_80056B18 = (u8 *)prim + 0x1C;
        prim->word04 = *words++;
        prim->word0C = *words;
        prim->word14 = words[1];
        ((u8 *)prim)[3] = 6;
        ((u8 *)prim)[7] = 0x30;
        if (flag != 0) {
            ((u8 *)prim)[7] = 0x32;
        }
        Gfx_AddPrimByDepth(depth, prim);
    }
}
