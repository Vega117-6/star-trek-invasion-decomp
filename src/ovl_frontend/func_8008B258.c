/** StarMap_DrawRegionOutline @ 0x8008B258 (FRONTEND.OVL) [confirmed]
 * For regions neither selected nor completed adds semi-transparent LineG2 on the non-shared edges
 * (StarMap_IsSharedEdge), color according to Campaign_IsMissionUnlocked
 */
#include "common.h"

typedef struct Face {
    s16 v0;
    s16 v1;
    s16 v2;
    s16 v3;
    u8 pad8[0x14];
} Face;

typedef struct Region {
    u8 pad0[0x12];
    s16 faceCount;
    u8 pad14[0xC];
    Face *faces;
} Region;

/* libgpu LINE_G2: the colour must be written as a word, the code after it */
typedef struct Prim {
    u8 pad0[3];
    u8 len;
    u8 r0;
    u8 g0;
    u8 b0;
    u8 code;
    u16 x0;
    u16 y0;
    u8 r1;
    u8 g1;
    u8 b1;
    u8 pad1;
    u16 x1;
    u16 y1;
} Prim;

typedef struct Vert {
    u16 x;
    u16 y;
} Vert;

s32 Campaign_IsMissionCompleted(s32 id);
s32 Campaign_IsMissionUnlocked(s32 id);
s32 StarMap_IsSharedEdge(s32 a, s32 b, s32 face, Region *region);
void AddPrim(s32 ot, Prim *prim);

extern Prim *D_80056B18;
extern s32 D_80056B1C;
extern s16 D_8005BD8C;
extern s32 D_800ABF4C;
extern s32 D_800AF5B8;
extern s32 D_800AF5DC;
extern s32 D_800AF5E0;
extern s32 D_800AF5E4;

#define EDGE(A, B) \
    if (StarMap_IsSharedEdge(A, B, i, region) == 0) { \
        prim = D_80056B18; \
        prim->x0 = verts[A].x; \
        prim->y0 = verts[A].y; \
        prim->x1 = verts[B].x; \
        prim->y1 = verts[B].y; \
        D_80056B18 = prim + 1; \
        *(s32 *)&prim->r0 = color; \
        *(s32 *)&prim->r1 = color; \
        prim->len = 4; \
        prim->code = 0x52; \
        AddPrim(D_80056B1C + 0xC80, prim); \
    }

void StarMap_DrawRegionOutline(Vert *verts, Region *region, s32 id) {
    s32 i;
    s32 color;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    Prim *prim;

    if (id != D_800ABF4C && Campaign_IsMissionCompleted(id) == 0) {
        if (Campaign_IsMissionUnlocked(id) != 0 || D_8005BD8C != 0) {
            color = (D_800AF5DC >> 9) + ((D_800AF5E0 >> 9) << 8) + ((D_800AF5E4 >> 9) << 16);
        } else {
            color = D_800AF5B8;
        }
        for (i = 0; i < region->faceCount; i++) {
            a = region->faces[i].v0;
            b = region->faces[i].v1;
            d = region->faces[i].v3;
            c = region->faces[i].v2;
            EDGE(a, b)
            EDGE(b, d)
            EDGE(d, c)
            EDGE(c, a)
        }
    }
}
