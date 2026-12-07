/** Fx_DrawSparkleLines @ 0x80025B20 (SLUS_009.24) [confirmed]
 * four semi-transparent LINE_G2 of 5 words (code 0x52, tag 4) from point (cx,cy) up/down/left/right, length
 * param_3 (black tip = colour 0, centre colour param_4), with Gfx_AddPrimByDepth(param_2); param_3==0 draws
 * nothing; positions from the CPU; only caller Obj_DrawBlinkLights 0x800257EC (cross of the blinking lights).
 */
#include "common.h"

void Gfx_AddPrimByDepth(void *ctx, void *prim);     /* extern */
extern void *D_80056B18;

/* primitiva linea a 0x14 byte */
typedef struct SparkleLinePrim {
    u32 header;   /* byte 3 = tipo */
    u32 word4;    /* 0 */
    u32 pts;      /* x/y pair of the point */
    u32 color;
    u32 origin;
} SparkleLinePrim;

void Fx_DrawSparkleLines(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    u16 pts[8];
    u32 *ptsWords;
    SparkleLinePrim *prim;
    s32 kind;
    s32 i;
    u32 origin;

    if (arg2 != 0) {
        pts[0] = *(u16 *)arg0;
        pts[1] = *((u16 *)arg0 + 1) - arg2;
        pts[2] = *(u16 *)arg0;
        pts[3] = *((u16 *)arg0 + 1) + arg2;
        pts[4] = *(u16 *)arg0 - arg2;
        pts[5] = *((u16 *)arg0 + 1);
        pts[6] = *(u16 *)arg0 + arg2;
        pts[7] = *((u16 *)arg0 + 1);
        i = 0;
        kind = 4;
        ptsWords = (u32 *)pts;
loop:
            prim = (SparkleLinePrim *)D_80056B18;
            D_80056B18 = (u8 *)prim + 0x14;
            i++;
            prim->pts = *ptsWords;
            origin = *(u32 *)arg0;
            ptsWords++;
            prim->word4 = 0;
            prim->color = arg3;
            *((u8 *)prim + 3) = kind;
            *((u8 *)prim + 7) = 0x52;
            prim->origin = origin;
            Gfx_AddPrimByDepth(arg1, prim);
        if (i < 4) goto loop;
    }
}
