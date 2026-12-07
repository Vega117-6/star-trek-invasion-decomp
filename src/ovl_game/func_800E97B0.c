/** Beam_ProjectChargeQuad @ 0x800E97B0 (GAME.OVL) [confirmed]
 * Like Beam_ProjectQuad but max width 0x80 and minimum 4, and also writes the vertices +0x4C/+0x54/+0x70/+0x78
 * of the primitive; used by Beam_UpdateShipBeams in the delay phase +0xA0/+0xA4 only on odd frames (800569BC&1).
 */
#include "common.h"

typedef union P2 {
    s32 w;
    struct {
        s16 x;
        s16 y;
    } v;
} P2;

typedef struct Cam {
    u8 pad00[8];
    s32 x;
    s32 y;
    s32 z;
} Cam;

typedef struct Quad {
    u8 pad00[0x3C];
    s16 aLoX;
    s16 aLoY;
    s32 pad40;
    s16 bLoX;
    s16 bLoY;
    s32 pad48;
    s32 aMid;
    s32 pad50;
    s32 bMid;
    u8 pad58[8];
    s16 aHiX;
    s16 aHiY;
    s32 pad64;
    s16 bHiX;
    s16 bHiY;
    s32 pad6C;
    s32 aMid2;
    s32 pad74;
    s32 bMid2;
} Quad;

extern Cam *g_CurrentCamera;
extern s16 *D_80056BF4;
extern u8 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;

s32 Gfx_ClipSegmentToView(s32 *a, s32 *b, s32 *out);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 RotTransPers(s16 *v, s32 *sxy, s32 *p, s32 *flag);

s32 Beam_ProjectChargeQuad(s32 *p0, s32 *p1, s32 unused, s32 scale, Quad *q, s32 *outSxy, s32 *outMid, s32 *outEnd) {
    s32 a[3];
    s32 b[3];
    s16 v[4];
    struct {
        s32 d[2];
        P2 s0;
        P2 s1;
        s32 shift;
        s32 flag;
    } L;
    s32 clip;
    s32 dx, dy, sx, sy, k, ky;
    s16 *e;
    s16 *tab;
    s32 w;
    Cam *cam = g_CurrentCamera;

    a[0] = p0[0] - cam->x;
    a[1] = p0[1] - cam->y;
    a[2] = p0[2] - cam->z;
    b[0] = p1[0] - cam->x;
    b[1] = p1[1] - cam->y;
    b[2] = p1[2] - cam->z;
    clip = Gfx_ClipSegmentToView(a, b, &L.shift);
    if ((clip & 4) == 0) {
        *outMid = 0;
        return 0;
    }
    SetRotMatrix(D_8005B400);
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetTransMatrix(D_8005B400);
    v[0] = a[0];
    v[1] = a[1];
    v[2] = a[2];
    L.d[0] = RotTransPers(v, (s32 *)&L.s0, &L.flag, &L.flag) << (L.shift + 2);
    v[0] = b[0];
    v[1] = b[1];
    v[2] = b[2];
    L.d[1] = RotTransPers(v, (s32 *)&L.s1, &L.flag, &L.flag) << (L.shift + 2);
    *outSxy = L.s1.w;
    if (L.d[0] <= 0) {
        L.d[0] = 1;
    }
    if (L.d[1] <= 0) {
        L.d[1] = 1;
    }
    dx = L.s0.v.x - L.s1.v.x;
    dy = L.s0.v.y - L.s1.v.y;
    if (dx < 0) {
        dx = -dx;
        sx = -1;
    } else {
        sx = 1;
    }
    if (dy < 0) {
        dy = -dy;
        sy = -1;
    } else {
        sy = 1;
    }
    while ((dx | dy) >= 0x20) {
        dx >>= 1;
        dy >>= 1;
    }
    tab = D_80056BF4;
    w = L.s0.w;
    *(s32 *)((u8 *)q + 0x70) = w;
    *(s32 *)((u8 *)q + 0x4C) = w;
    w = L.s1.w;
    *(s32 *)((u8 *)q + 0x78) = w;
    *(s32 *)((u8 *)q + 0x54) = w;
    k = scale / L.d[0];
    e = tab + (dx * 32 + dy) * 2;
    if (k > 0x80) {
        k = 0x80;
    }
    if (k <= 0) {
        k = 1;
    }
    ky = k * sy;
    k = k * sx;
    q->aLoX = L.s0.v.x - ((e[0] * k) >> 12);
    q->aLoY = L.s0.v.y - ((e[1] * ky) >> 13);
    q->aHiX = L.s0.v.x + ((e[0] * k) >> 12);
    q->aHiY = L.s0.v.y + ((e[1] * ky) >> 13);
    k = scale / L.d[1];
    if (k > 0x80) {
        k = 0x80;
    }
    if (k < 4) {
        k = 4;
    }
    ky = k * sy;
    k = k * sx;
    q->bLoX = L.s1.v.x - ((e[0] * k) >> 12);
    q->bLoY = L.s1.v.y - ((e[1] * ky) >> 13);
    q->bHiX = L.s1.v.x + ((e[0] * k) >> 12);
    q->bHiY = L.s1.v.y + ((e[1] * ky) >> 13);
    *outMid = (L.d[0] + L.d[1]) >> 1;
    *outEnd = L.d[1];
    return clip;
}
