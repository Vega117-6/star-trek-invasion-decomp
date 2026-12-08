#include "common.h"
/** Gfx_DrawStarCross @ 0x8001A6CC (SLUS_009.24) [confirmed]
 * 4 LINE_G2 (code 0x50|2, 0x14 bytes) from the primitive buffer 0x80056B18: param_4 colour at the centre, black
 * (+0xC=0) at the ends; two horizontal at +/-param_3 and two vertical at +/-param_3/2; inserted with
 * Gfx_AddPrimByDepth(param_2); called only from Obj_DrawLightPoints.
 */

typedef struct StarPrim {
    u8 pad0[3];
    u8 len;
    s32 color;
    u16 x0;
    u16 y0;
    s32 zero;
    u16 x1;
    u16 y1;
} StarPrim;

extern StarPrim *D_80056B18;
extern void Gfx_AddPrimByDepth(s32, void *);

#define CODE(p) (((u8 *)(p))[7])

void Gfx_DrawStarCross(u16 *pos, s32 depth, s32 size, s32 color) {
    if (size != 0) {
        D_80056B18->x0 = pos[0];
        D_80056B18->y0 = pos[1];
        D_80056B18->x1 = pos[0] + size;
        D_80056B18->y1 = pos[1];
        *(s32 *)((u8 *)D_80056B18 + 4) = color;
        *(s32 *)((u8 *)D_80056B18 + 12) = 0;
        D_80056B18->len = 4;
        CODE(D_80056B18) = 0x50;
        CODE(D_80056B18) |= 2;
        Gfx_AddPrimByDepth(depth, D_80056B18);
        D_80056B18[1].x0 = pos[0];
        D_80056B18[1].y0 = pos[1];
        D_80056B18[1].x1 = pos[0] - size;
        D_80056B18++;
        D_80056B18->y1 = pos[1];
        *(s32 *)((u8 *)D_80056B18 + 4) = color;
        *(s32 *)((u8 *)D_80056B18 + 12) = 0;
        D_80056B18->len = 4;
        CODE(D_80056B18) = 0x50;
        CODE(D_80056B18) |= 2;
        Gfx_AddPrimByDepth(depth, D_80056B18);
        D_80056B18[1].x0 = pos[0];
        D_80056B18[1].y0 = pos[1];
        D_80056B18[1].x1 = pos[0];
        D_80056B18++;
        D_80056B18->y1 = pos[1] + (size >> 1);
        *(s32 *)((u8 *)D_80056B18 + 4) = color;
        *(s32 *)((u8 *)D_80056B18 + 12) = 0;
        D_80056B18->len = 4;
        CODE(D_80056B18) = 0x50;
        CODE(D_80056B18) |= 2;
        Gfx_AddPrimByDepth(depth, D_80056B18);
        D_80056B18[1].x0 = pos[0];
        D_80056B18[1].y0 = pos[1];
        D_80056B18[1].x1 = pos[0];
        D_80056B18++;
        D_80056B18->y1 = pos[1] - (size >> 1);
        *(s32 *)((u8 *)D_80056B18 + 4) = color;
        *(s32 *)((u8 *)D_80056B18 + 12) = 0;
        D_80056B18->len = 4;
        CODE(D_80056B18) = 0x50;
        CODE(D_80056B18) |= 2;
        Gfx_AddPrimByDepth(depth, D_80056B18);
        D_80056B18++;
    }
}
