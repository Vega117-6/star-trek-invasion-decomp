/** Fx_DrawVortexRings @ 0x8008FEA4 (GAME.OVL) [confirmed]
 * Verified: three rings of 33 SVECTOR (alloc 0x108 each in Mission_SpawnVortexObject, radii 0x80115F6C/70/74,
 * angle step 0x80) at +0x60/+0x64/+0x68, projected 3 at a time with gte_ldv3/rtpt/stsxy3/stszotz (32 segments);
 * per segment 2 POLY_G4 (code 0x38|2 = 0x3A semi-transparent, tag 8 words, prim 0x24 bytes) linked with
 * AddPrim(DAT_80056b1c+0x26EC): quad between ring +0x60 and +0x64 with color 0 -> +0x58, and quad between +0x64
 * and +0x68 with color +0x5C -> 0, skipped if GTE FLAG has errors or SZ<=0; with +0x96 != 0 interpolates colors
 * (+0x98..+0xBA) over +0x96 frames. The caller does not appear in the decompilation (draw installed by
 * Mission_SpawnVortexObject via an undecompiled label LAB_8008F6C8, hypothesis).
 */
#include "common.h"

typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 x, y; } DVECTOR;
typedef union { s32 w; struct { s16 x, y; } v; s32 pad[2]; } SXY;
typedef struct {
    u32 tag;
    u32 rgb0;
    DVECTOR xy0;
    u32 rgb1;
    DVECTOR xy1;
    u32 rgb2;
    DVECTOR xy2;
    u32 rgb3;
    DVECTOR xy3;
} PolyG4;
typedef struct {
    u8 pad00[0x58];
    s32 color1;
    s32 color0;
    SVECTOR *ring2;
    SVECTOR *ring1;
    SVECTOR *ring0;
    u8 pad6C[0x2A];
    u16 fadeTimer;
    s32 acc[6];
    s16 step[6];
} Vortex;

#define XY(v) (*(s32 *)&(v))

extern void AddPrim(void *ot, void *prim);
extern PolyG4 *D_80056B18;
extern u8 *D_80056B1C;

void Fx_DrawVortexRings(Vortex *obj) {
    SXY a0, a1, a2;
    SXY b0, b1, b2;
    s32 p;
    s32 flag;
    s32 otz;
    SVECTOR *v0;
    SVECTOR *v1;
    SVECTOR *v2;
    s32 c0;
    s32 c1;
    s32 i;
    PolyG4 *prim;

    v0 = obj->ring0;
    v1 = obj->ring1;
    v2 = obj->ring2;
    gte_ldv3(v0, v1, v2);
    gte_rtpt();
    gte_stsxy3(&a0, &a1, &a2);
    gte_stdp(&p);
    gte_stflg(&flag);
    gte_stszotz(&otz);
    v0++;
    v1++;
    v2++;
    if (obj->fadeTimer == 0) {
        c0 = obj->color0;
        c1 = obj->color1;
    } else {
        obj->acc[0] += obj->step[0];
        obj->acc[1] += obj->step[1];
        obj->acc[2] += obj->step[2];
        obj->acc[3] += obj->step[3];
        obj->acc[4] += obj->step[4];
        obj->acc[5] += obj->step[5];
        c0 = (obj->acc[0] >> 8) + ((obj->acc[1] >> 8) << 8) + ((obj->acc[2] >> 8) << 16);
        c1 = (obj->acc[3] >> 8) + ((obj->acc[4] >> 8) << 8) + ((obj->acc[5] >> 8) << 16);
        if (--obj->fadeTimer == 0) {
            obj->color0 = c0;
            obj->color1 = c1;
        }
    }
    for (i = 0; i < 32; i++) {
        gte_ldv3(v0, v1, v2);
        gte_rtpt();
        gte_stsxy3(&b0, &b1, &b2);
        gte_stdp(&p);
        gte_stflg(&flag);
        gte_stszotz(&otz);
        if (!(flag & 0xFFFF0000) && otz > 0) {
            prim = D_80056B18;
            D_80056B18 = prim + 1;
            XY(prim->xy0) = a2.w;
            XY(prim->xy1) = b2.w;
            XY(prim->xy2) = a1.w;
            XY(prim->xy3) = b1.w;
            *(long *)&prim->rgb0 = 0;
            *(long *)&prim->rgb1 = 0;
            *(long *)&prim->rgb2 = c1;
            *(long *)&prim->rgb3 = c1;
            ((u8 *)prim)[3] = 8;
            ((u8 *)prim)[7] = 0x3A;
            AddPrim(D_80056B1C + 0x26EC, prim);
            prim = D_80056B18;
            D_80056B18 = prim + 1;
            XY(prim->xy0) = a1.w;
            XY(prim->xy1) = b1.w;
            XY(prim->xy2) = a0.w;
            XY(prim->xy3) = b0.w;
            *(long *)&prim->rgb0 = c0;
            *(long *)&prim->rgb1 = c0;
            *(long *)&prim->rgb2 = 0;
            *(long *)&prim->rgb3 = 0;
            ((u8 *)prim)[3] = 8;
            ((u8 *)prim)[7] = 0x3A;
            AddPrim(D_80056B1C + 0x26EC, prim);
        }
        v0++;
        v1++;
        v2++;
        a0.v.x = b0.v.x;
        a0.v.y = b0.v.y;
        a1.v.x = b1.v.x;
        a1.v.y = b1.v.y;
        a2.v.x = b2.v.x;
        a2.v.y = b2.v.y;
    }
}
