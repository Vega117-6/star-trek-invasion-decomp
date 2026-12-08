#include "common.h"
/** Backdrop_InitRingTables @ 0x80032BD8 (SLUS_009.24) [confirmed]
 * Verified: if 0x80056B5C==0 allocates Mem_Alloc(0x800) = 256 SVECTOR of 8 bytes: 128 inner points
 * (x=sin*0x555>>10, y=cos*0x555>>10, z=0; real amplitude 0x1554 because rsin reaches 0x1000) and 128 outer at
 * +0x400 bytes (x=sin*0x23CD>>12, y=cos*0x23CD>>12), angle from -0xC00 in steps of 0x20 for 128 steps (full
 * turn); then allocates 0x80056B54 (0x800 bytes = 128 records of 16 bytes with 4 pointers) as quads (i, i+1,
 * 128+i, 128+i+1) mod 128 inside the SXY buffer 0x80056B60 (not allocated here). Only caller:
 * Backdrop_CreateRingPrims. Renamed: belongs to the background-object rings.
 */

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} RingVertex;

typedef struct {
    void *v0;
    void *v1;
    void *v2;
    void *v3;
} RingQuad;

extern void *Mem_Alloc(s32 size);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);

RingVertex *D_80056B5C;
s32 *D_80056B60;
RingQuad *D_80056B54;

void Backdrop_InitRingTables(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 angle;
    s32 s;
    s32 c;
    RingVertex *v;
    RingQuad *q;
    s32 *verts;

    if (D_80056B5C == 0) {
        D_80056B5C = Mem_Alloc(0x800);
        angle = -0xC00;
        for (i = 0; i < 128; i++) {
            s = rsin(angle);
            c = rcos(angle);
            v = &D_80056B5C[i];
            angle += 0x20;
            v[0].x = (u32)(s * 1365) >> 10;
            v[0].y = (u32)(c * 1365) >> 10;
            v[128].x = (s * 9165) >> 12;
            v[0].z = 0;
            v[128].y = (c * 9165) >> 12;
            v[128].z = 0;
        }
        D_80056B54 = Mem_Alloc(0x800);
        verts = D_80056B60;
        for (i = 0, q = D_80056B54; i < 1; i++) {
            s32 row = i * 128;
            for (j = 0; j < 128; j++) {
                k = (j + 1) & 0x7F;
                q[row + j].v0 = &verts[row + j];
                q[row + j].v1 = &verts[row + k];
                q[row + j].v2 = &verts[(i + 1) * 128 + j];
                q[row + j].v3 = &verts[(i + 1) * 128 + k];
            }
        }
    }
}
