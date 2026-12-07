#include "common.h"

void ApplyMatrixLV(void *m, s32 *in, s32 *out);
void Gfx_AddPrimByDepth(s32 depth, void *prim);
void Math_CopyMatrixRot(void *dst, void *src);
void Math_LookAtMatrix(s32 *dir, s32 *up, void *out);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_RotateMatrixX(void *src, void *dst, s32 a);
void Math_RotateMatrixY(void *src, void *dst, s32 a);
void Model_DrawAt(s32 model, void *pos, void *mat, s32 flags, s32 a, s32 b, s32 c);
s32 Model_IsInView(s32 r, s32 a, s32 *pos);
s32 RotTransPers(void *v, void *sxy, s32 *p, s32 *flag);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 rsin(s32 a);
s32 rcos(s32 a);

extern s32 D_80056960;
extern s32 D_80056964;
extern s32 D_8005696C;
extern s32 g_FrameCounter;
extern u8 * volatile D_80056B18;
extern u8 *g_CurrentCamera;
extern u8 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;

typedef struct {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x34];
    s32 spin;
    u8 pad58[4];
    u8 *parent;
    u8 pad60[0x100];
    s16 model;
} Well;

typedef union {
    s32 w;
    struct {
        s16 x, y;
    } v;
    s32 pad[2];
} SxyPair;

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define CAMW(o) (*(s32 *)(g_CurrentCamera + (o)))

void func_800CA8AC(Well *obj)
{
    u8 mat[32];
    s32 rel[4];
    s32 up[4];
    s16 sv[4];
    SxyPair sxy[5];
    s32 d[4];
    s32 depth;
    s32 shift;
    s32 m;
    s32 r1, r2;
    s32 a, b;
    s32 ang;
    s32 i;
    u8 *p;

    rel[0] = obj->x - CAMW(8);
    rel[1] = obj->y - CAMW(0xC);
    rel[2] = obj->z - CAMW(0x10);
    ApplyMatrixLV(D_8005B400, rel, rel);
    if (Model_IsInView(15000, 0, rel) == 0) {
        return;
    }
    if (*(s8 *)(obj->parent + 0xC) == 0) {
        obj->parent = NULL;
    }
    rel[0] = CAMW(8) - obj->x;
    rel[1] = CAMW(0xC) - obj->y;
    rel[2] = CAMW(0x10) - obj->z;
    up[2] = 0;
    up[0] = -0xFFF;
    up[1] = 0;
    Math_LookAtMatrix(rel, up, mat);
    if (obj->parent != NULL) {
        Math_CopyMatrixRot(mat, obj->parent + 0x10C);
    }
    Math_RotateMatrixX(mat, mat, 0x400);
    obj->spin += 10;
    Math_RotateMatrixY(mat, mat, obj->spin);
    D_8005696C = 1;
    D_80056960 = 2;
    D_80056964 = 0x404040;
    Model_DrawAt(obj->model, &obj->x, mat, -1, 0, 0, 0);
    D_8005696C = 0;
    D_80056960 = 0;
    D_80056964 = 0;
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(D_8005B400);
    SetTransMatrix(D_8005B400);
    d[0] = obj->x - CAMW(8);
    d[1] = obj->y - CAMW(0xC);
    d[2] = obj->z - CAMW(0x10);
    m = __builtin_abs(d[0]) | __builtin_abs(d[1]) | __builtin_abs(d[2]);
    shift = 0;
    for (m >>= 14; m != 0; m >>= 1) {
        shift++;
    }
    sv[0] = d[0] >> shift;
    sv[1] = d[1] >> shift;
    sv[2] = d[2] >> shift;
    depth = RotTransPers(sv, &sxy[0], &depth, &depth);
    if (depth < 0x33) {
        return;
    }
    depth <<= shift + 2;
    r1 = 120000 / depth;
    r1 += (r1 * rsin(g_FrameCounter << 7)) >> 14;
    r2 = r1 + ((r1 * Math_RandRange(300, 2000)) >> 12);
    sxy[2].v.x = sxy[0].v.x + ((rsin(0xF00) * r1) >> 12);
    sxy[2].v.y = sxy[0].v.y - ((rcos(0xF00) * r1) >> 13);
    sxy[4].v.x = sxy[0].v.x + ((rsin(0xF00) * r2) >> 12);
    sxy[4].v.y = sxy[0].v.y - ((rcos(0xF00) * r2) >> 13);
    ang = 0;
    depth -= 1000;
    if (depth < 100) {
        depth = 100;
    }
    for (i = 0; i < 16; i++) {
        sxy[1].w = sxy[2].w;
        sxy[3].w = sxy[4].w;
        sxy[2].v.x = sxy[0].v.x + ((rsin(ang) * r1) >> 12);
        sxy[2].v.y = sxy[0].v.y - ((rcos(ang) * r1) >> 13);
        sxy[4].v.x = sxy[0].v.x + ((rsin(ang) * r2) >> 12);
        sxy[4].v.y = *(volatile u16 *)&sxy[0].v.y - ((rcos(ang) * r2) >> 13);
        p = D_80056B18;
        D_80056B18 = p + 0x1C;
        *(s32 *)(p + 8) = sxy[0].w;
        *(s32 *)(p + 0x10) = sxy[1].w;
        *(s32 *)(p + 0x18) = sxy[2].w;
        *(s32 *)(p + 4) = 0x303030;
        p[3] = 6;
        *(s32 *)(p + 0xC) = 0;
        *(s32 *)(p + 0x14) = 0;
        p[7] = 0x30;
        Gfx_AddPrimByDepth(depth, p);
        p = D_80056B18;
        D_80056B18 = p + 0x24;
        *(s32 *)(p + 8) = sxy[1].w;
        *(s32 *)(p + 0x10) = sxy[2].w;
        *(s32 *)(p + 0x18) = sxy[3].w;
        *(s32 *)(p + 0x20) = sxy[4].w;
        *(s32 *)(p + 4) = 0x539925;
        *(s32 *)(p + 0xC) = 0x539925;
        p[3] = 8;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x1C) = 0;
        p[7] = 0x3A;
        Gfx_AddPrimByDepth(depth, p);
        ang = (ang + 0x100) & 0xFFF;
    }
}
