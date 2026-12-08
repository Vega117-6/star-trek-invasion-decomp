#include "common.h"
/** Beam_ProjectQuad @ 0x800E8EC8 (GAME.OVL) [confirmed]
 * Subtracts the camera (80058C98+8..0x10), clips with Gfx_ClipSegmentToView, projects the two endpoints with
 * RotTransPers and writes into param_5 (primitive) the wide vertices param_3/depth (max 0x2A) using the
 * direction table 80056BF4; returns flag and depth for Gfx_AddPrimByDepth; callers UpdateHeldBeams and
 * UpdateShipBeams.
 */

typedef struct { s32 pad0[2]; s32 x; s32 y; s32 z; } Camera;
typedef struct { s16 x; s16 y; s16 z; s16 pad; } SVec;
typedef struct { s16 x; s16 y; } Pt;

extern Camera *D_80058C98;
extern s32 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern Pt *D_80056BF4;

s32 Gfx_ClipSegmentToView(s32 *a, s32 *b, s32 *shift);
void SetRotMatrix(s32 *m);
void SetTransMatrix(s32 *m);
s32 RotTransPers(SVec *v, s32 *sxy, s32 *p, s32 *flag);

#define H(o) (*(s16 *)((u8 *)quad + (o)))

s32 Beam_ProjectQuad(s32 *p0, s32 *p1, s32 w0, s32 w1, u8 *quad, s32 *out0, s32 *outDepth, s32 *outDepth1) {
    s32 a[3];
    s32 b[3];
    SVec sv;
    s32 d[2];
    Pt q[2];
    s32 shift;
    s32 flag;
    s32 res;
    Camera *cam;
    s32 dx, dy, sx, sy, k, kx, ky;
    Pt *t;

    cam = D_80058C98;
    a[0] = p0[0] - cam->x;
    a[1] = p0[1] - cam->y;
    a[2] = p0[2] - cam->z;
    b[0] = p1[0] - cam->x;
    b[1] = p1[1] - cam->y;
    b[2] = p1[2] - cam->z;
    res = Gfx_ClipSegmentToView(a, b, &shift);
    if (!(res & 4)) {
        *outDepth = 0;
        return 0;
    }
    SetRotMatrix(D_8005B400);
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetTransMatrix(D_8005B400);
    sv.x = a[0];
    sv.y = a[1];
    sv.z = a[2];
    d[0] = RotTransPers(&sv, (s32 *)&q[0], &flag, &flag) << (shift + 2);
    sv.x = b[0];
    sv.y = b[1];
    sv.z = b[2];
    d[1] = RotTransPers(&sv, (s32 *)&q[1], &flag, &flag) << (shift + 2);
    *out0 = *(s32 *)&q[1];
    if (d[0] <= 0) d[0] = 1;
    if (d[1] <= 0) d[1] = 1;
    dx = q[0].x - q[1].x;
    dy = q[0].y - q[1].y;
    if (dx < 0) { dx = -dx; sx = -1; } else sx = 1;
    if (dy < 0) { dy = -dy; sy = -1; } else sy = 1;
    while ((dx | dy) >= 32) {
        dx >>= 1;
        dy >>= 1;
    }
    k = w0 / d[0];
    t = D_80056BF4 + (dx * 32 + dy);
    if (k > 42) k = 42;
    if (k <= 0) k = 1;
    ky = k * sy;
    k = k * sx;
    if (sx * sy == 1) {
        H(0x2C) = (u16)q[0].x - ((t->x * k) >> 12);
        H(0x2E) = (u16)q[0].y - ((t->y * ky) >> 13);
        H(0x14) = (u16)q[0].x + ((t->x * k) >> 12);
        H(0x16) = (u16)q[0].y + ((t->y * ky) >> 13);
    } else {
        H(0x14) = (u16)q[0].x - ((t->x * k) >> 12);
        H(0x16) = (u16)q[0].y - ((t->y * ky) >> 13);
        H(0x2C) = (u16)q[0].x + ((t->x * k) >> 12);
        H(0x2E) = (u16)q[0].y + ((t->y * ky) >> 13);
    }
    k = w0 / d[1];
    if (k > 42) k = 42;
    if (k <= 0) k = 1;
    ky = k * sy;
    k = k * sx;
    if (sx * sy == 1) {
        H(0x20) = (u16)q[1].x - ((t->x * k) >> 12);
        H(0x22) = (u16)q[1].y - ((t->y * ky) >> 13);
        H(0x8) = (u16)q[1].x + ((t->x * k) >> 12);
        H(0xA) = (u16)q[1].y + ((t->y * ky) >> 13);
    } else {
        H(0x8) = (u16)q[1].x - ((t->x * k) >> 12);
        H(0xA) = (u16)q[1].y - ((t->y * ky) >> 13);
        H(0x20) = (u16)q[1].x + ((t->x * k) >> 12);
        H(0x22) = (u16)q[1].y + ((t->y * ky) >> 13);
    }
    *(s32 *)(quad + 0x4C) = *(s32 *)(quad + 0x70) = *(s32 *)&q[0];
    *(s32 *)(quad + 0x54) = *(s32 *)(quad + 0x78) = *(s32 *)&q[1];
    k = w1 / d[0];
    if (k > 128) k = 128;
    if (k < 4) k = 4;
    ky = k * sy;
    k = k * sx;
    H(0x3C) = (u16)q[0].x - ((t->x * k) >> 12);
    H(0x3E) = (u16)q[0].y - ((t->y * ky) >> 13);
    H(0x60) = (u16)q[0].x + ((t->x * k) >> 12);
    H(0x62) = (u16)q[0].y + ((t->y * ky) >> 13);
    k = w1 / d[1];
    if (k > 128) k = 128;
    if (k < 4) k = 4;
    ky = k * sy;
    k = k * sx;
    H(0x44) = (u16)q[1].x - ((t->x * k) >> 12);
    H(0x46) = (u16)q[1].y - ((t->y * ky) >> 13);
    H(0x68) = (u16)q[1].x + ((t->x * k) >> 12);
    H(0x6A) = (u16)q[1].y + ((t->y * ky) >> 13);
    *outDepth = (d[0] + d[1]) >> 1;
    *outDepth1 = d[1];
    return res;
}
