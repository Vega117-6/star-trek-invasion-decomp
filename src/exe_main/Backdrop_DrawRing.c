#include "common.h"
/** Backdrop_DrawRing @ 0x80032F50 (SLUS_009.24) [confirmed]
 * Verified: SetRotMatrix(param_2), SetTransMatrix(0x8005B430), Gte_TransformVertices(table 0x80056B5C -> SXY
 * 0x80056B60, SZ 0x80056B58, count 0x80056B50); RotTransPers of the point (0x800569FC, 0x80056A00) as centre;
 * for the 128 quads writes the XYs from the pointers in 0x80056B54 into the POLY_FT4 of Backdrop_CreateRingPrims
 * (param_3, +0x1400 if 0x800569BC is odd) and adds them: if the depth of vertex i (SZ<<0x80056AE0) is less than
 * the centre's, with Gfx_AddPrimByDepth(900000), otherwise with AddPrim into OT+0x303C. Exits if the centre is
 * behind the camera. Positions from the GTE (vertices). No caller in the decompile: called from GAME 0x8008ADC0
 * (docs/mapping/exe_r2.md).
 */

typedef struct SVector {
    s16 vx, vy, vz, pad;
} SVector;

typedef struct PolyFT4 {
    u32 tag;
    u32 rgbCode;
    s32 xy0;
    u16 uv0;
    u16 clut;
    s32 xy1;
    u16 uv1;
    u16 tpage;
    s32 xy2;
    u16 uv2;
    u16 pad1;
    s32 xy3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

extern void SetRotMatrix(void *m);
extern void SetTransMatrix(void *m);
extern void Gte_TransformVertices(void *a, void *b, void *c, void *d);
extern s32 RotTransPers(SVector *v, s32 *sxy, s32 *p, s32 *flag);
extern void AddPrim(void *ot, void *prim);
extern void Gfx_AddPrimByDepth(s32 depth, void *prim);

extern s32 D_80056AE0;
extern s32 D_800569BC;
extern u8 *D_80056B1C;
extern u8 D_8005B430[];

SVector D_800569FC;
void *D_80056B5C;
void *D_80056B60;
s16 *D_80056B58;
void *D_80056B50;
s32 ***D_80056B54;

void Backdrop_DrawRing(s32 arg0, void *matrix, PolyFT4 *prims) {
    SVector v;
    s32 sxy[2];
    s32 tmp[2];
    s32 depth;
    PolyFT4 *p;
    s32 ***q;
    s32 i;
    s32 *xy;

    v = D_800569FC;
    SetRotMatrix(matrix);
    SetTransMatrix(D_8005B430);
    Gte_TransformVertices(D_80056B5C, D_80056B60, D_80056B58, D_80056B50);
    depth = RotTransPers(&v, sxy, tmp, tmp) << (D_80056AE0 + 2);
    if (depth > 0) {
        p = prims;
        if (D_800569BC & 1) {
            p += 0x80;
        }
        q = D_80056B54;
        for (i = 0; i < 0x80; i++) {
            xy = &p->xy0;
            *xy = *q[0];
            xy = &p->xy1;
            *xy = *q[1];
            xy = &p->xy2;
            *xy = *q[2];
            xy = &p->xy3;
            *xy = *q[3];
            if ((D_80056B58[i] << D_80056AE0) >= depth) {
                AddPrim(D_80056B1C + 0x303C, p);
            } else {
                Gfx_AddPrimByDepth(0xDBBA0, p);
            }
            q += 4;
            p++;
        }
    }
}
