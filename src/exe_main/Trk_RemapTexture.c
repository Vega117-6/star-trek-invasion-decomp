/** Trk_RemapTexture @ 0x8002DAC0 (SLUS_009.24) [confirmed]
 * For the 6 primitive lists of the mesh (counts +0x10..+0x1A, arrays +0x1C..+0x30) rewrites tpage, clut and UV
 * offsets of primitives with tpage==param_3|0x8000 to the position returned by Tim_Upload. In the last two lists
 * also forces colour 0x60 (0x80 if 0x80056AC8==5).
 */
#include "common.h"

typedef struct { u8 pad0[8]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u8 pad1[6]; } PrimA;
typedef struct { u8 pad0[0xC]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u16 uv3; u8 pad1[4]; } PrimB;
typedef struct { u8 pad0[0xC]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u8 pad1[0xE]; } PrimC;
typedef struct { u8 pad0[0x10]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u16 uv3; u8 pad1[0x10]; } PrimD;
typedef struct { u8 pad0[0xC]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u8 pad1[0x10]; u16 f26; u16 g28; u16 f2A; u8 g2C[4]; s32 c0; s32 c1; s32 c2; } PrimE;
typedef struct { u8 pad0[0x10]; u16 uv0; u16 clut; u16 uv1; u16 tpage; u16 uv2; u16 uv3; u8 pad1[0x12]; u16 f2E; u16 g30; u16 f32; u8 g34[4]; s32 c0; s32 c1; s32 c2; s32 c3; } PrimF;
typedef struct { u8 pad0[6]; s16 v6; s16 v8; s16 vA; } TexInfo;
typedef struct { TexInfo *info; u16 w4; u16 w6; } TexRef;
typedef struct {
    u8 pad0[0x10];
    s16 nA; s16 nB; s16 nC; s16 nD; s16 nE; s16 nF;
    PrimA *a; PrimB *b; PrimC *c; PrimD *d; PrimE *e; PrimF *f;
} Mesh;
typedef struct { s16 x, y, w, h; s16 cx, cy; } TexRect;

extern s32 D_80056AC8;
extern TexRect *D_80056B68;

#define getTPage(tp, abr, x, y) ((((tp)&0x3)<<7)|(((abr)&0x3)<<5)|(((y)&0x100)>>4)|(((x)&0x3ff)>>6)|(((y)&0x200)<<2))
#define getClut(x, y) (((y)<<6)|(((x)>>4)&0x3f))
#define REMAP(v) (((v) & 0xFF) + tx + ((((v) >> 8) + ty) << 8))

void Trk_RemapTexture(TexRef *ref, Mesh *mesh, s32 flags) {
    s32 i;
    TexInfo *info;
    s32 tx, ty, clut, tpage;
    s32 key;
    s32 eclut, etpage;
    PrimA *pA; PrimB *pB; PrimC *pC; PrimD *pD; PrimE *pE; PrimF *pF;

    info = ref->info;
    clut = (ref->w6 << 6) + ((s16)ref->w4 >> 4);
    tx = info->v8;
    ty = info->vA;
    tpage = info->v6 + 0x20;
    key = flags | 0x8000;
    for (i = 0, pA = mesh->a; i < mesh->nA; i++, pA++) {
        if (pA->tpage == key) {
            pA->clut = clut;
            pA->tpage = tpage;
            pA->uv0 = REMAP(pA->uv0);
            pA->uv1 = REMAP(pA->uv1);
            pA->uv2 = REMAP(pA->uv2);
        }
    }
    for (i = 0, pB = mesh->b; i < mesh->nB; i++, pB++) {
        if (pB->tpage == key) {
            pB->clut = clut;
            pB->tpage = tpage;
            pB->uv0 = REMAP(pB->uv0);
            pB->uv1 = REMAP(pB->uv1);
            pB->uv2 = REMAP(pB->uv2);
            pB->uv3 = REMAP(pB->uv3);
        }
    }
    for (i = 0, pC = mesh->c; i < mesh->nC; i++, pC++) {
        if (pC->tpage == key) {
            pC->clut = clut;
            pC->tpage = tpage;
            pC->uv0 = REMAP(pC->uv0);
            pC->uv1 = REMAP(pC->uv1);
            pC->uv2 = REMAP(pC->uv2);
        }
    }
    for (i = 0, pD = mesh->d; i < mesh->nD; i++, pD++) {
        if (pD->tpage == key) {
            pD->clut = clut;
            pD->tpage = tpage;
            pD->uv0 = REMAP(pD->uv0);
            pD->uv1 = REMAP(pD->uv1);
            pD->uv2 = REMAP(pD->uv2);
            pD->uv3 = REMAP(pD->uv3);
        }
    }
    eclut = getClut(D_80056B68->cx, D_80056B68->cy);
    etpage = getTPage(0, 1, D_80056B68->x, D_80056B68->y);
    for (i = 0, pE = mesh->e; i < mesh->nE; i++, pE++) {
        if (pE->tpage == key) {
            pE->clut = clut;
            pE->tpage = tpage;
            pE->uv0 = REMAP(pE->uv0);
            pE->uv1 = REMAP(pE->uv1);
            pE->uv2 = REMAP(pE->uv2);
        }
        if (D_80056AC8 == 5) { pE->c0 = 0x808080; pE->c1 = 0x808080; pE->c2 = 0x808080; }
        else { pE->c0 = 0x606060; pE->c1 = 0x606060; pE->c2 = 0x606060; }
        pE->f26 = eclut;
        pE->f2A = etpage;
        info = (TexInfo *)tx; info = (TexInfo *)ty; info = (TexInfo *)tx; info = (TexInfo *)ty;
        info = (TexInfo *)tx; info = (TexInfo *)ty; info = (TexInfo *)tx; info = (TexInfo *)ty;
    }
    for (i = 0, pF = mesh->f; i < mesh->nF; i++, pF++) {
        if (pF->tpage == key) {
            pF->clut = clut;
            pF->tpage = tpage;
            pF->uv0 = REMAP(pF->uv0);
            pF->uv1 = REMAP(pF->uv1);
            pF->uv2 = REMAP(pF->uv2);
            pF->uv3 = REMAP(pF->uv3);
        }
        if (D_80056AC8 == 5) { pF->c0 = 0x808080; pF->c1 = 0x808080; pF->c2 = 0x808080; pF->c3 = 0x808080; }
        else { pF->c0 = 0x606060; pF->c1 = 0x606060; pF->c2 = 0x606060; pF->c3 = 0x606060; }
        pF->f2E = eclut;
        pF->f32 = etpage;
    }
}
