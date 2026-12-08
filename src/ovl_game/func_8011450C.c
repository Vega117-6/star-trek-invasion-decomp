#include "common.h"
/** Arena_DrawBoundaryWall @ 0x8011450C (GAME.OVL) [confirmed]
 * With param_1=axis, param_2=half-side, param_3=center (obj+0x54): if the camera is less than 0x21388 from the
 * face it draws a grid of step 22000 (0xABE<<3) with semi-transparent lines code 0x52 color 0x5240C0C0 modulated
 * by rsin(800569BC<<7); callback 80114FF8 calls it for axes 0 1 2.
 */

typedef struct {
    s16 m[3][3];
    s32 t[3];
} Matrix;

typedef struct {
    s32 sxy;
    u32 color;
} GridPoint;

typedef struct {
    s32 sxy;
    s32 unk4;
    s32 p;
    s32 lastSxy;
    u32 color;
    u32 lastColor;
} PointState;

typedef struct {
    u32 addr : 24;
    u32 len : 8;
} Tag;

typedef struct {
    u8 pad[8];
    s32 pos[3];
} CamState;

extern s32 g_FrameCounter;
extern u8 *D_80056B1C;
extern u32 *D_80056B18;
typedef struct { u32 *p; } PrimHead;

extern CamState *g_CurrentCamera;
extern GridPoint D_80059AD8[];

s32 rsin(s32);
u32 Gfx_ScaleColor(u32, s32);
void Math_SetIdentityMatrix(Matrix *);
s32 Cam_ObjectViewMatrix(s32 *, Matrix *, Matrix *);
void SetRotMatrix(Matrix *);
void SetTransMatrix(Matrix *);
s32 RotTransPers(s16 *, s32 *, s32 *, s32 *);

void Arena_DrawBoundaryWall(s32 axis, s32 margin, s32 *pos) {
    s32 origin[4];
    s16 v[4];
    Matrix identity;
    Matrix view;
    s32 lo[4];
    s32 hi[4];
    s16 slo[4];
    s16 shi[4];
    PointState st;
    u32 baseColor;
    u32 *ot;
    u32 *prim;
    s32 shift;
    s32 z;
    GridPoint *g;
    u32 c;
    u32 col;
    s32 sx;
    s32 t;

    baseColor = Gfx_ScaleColor(0x5240C0C0, (rsin(g_FrameCounter << 7) >> 2) + 0xB54);
    ot = (u32 *)(D_80056B1C + 0x2870);
    Math_SetIdentityMatrix(&identity);
    origin[0] = (g_CurrentCamera->pos[0] / 22000) * 22000;
    origin[1] = (g_CurrentCamera->pos[1] / 22000) * 22000;
    origin[2] = (g_CurrentCamera->pos[2] / 22000) * 22000;
    lo[0] = -132000;
    lo[1] = -132000;
    lo[2] = -132000;
    hi[0] = 132000;
    hi[1] = 132000;
    hi[2] = 132000;
    lo[axis] = 0;
    hi[axis] = 0;
    if (origin[axis] < pos[axis]) {
        t = margin + -136072;
        if (pos[axis] - t < origin[axis]) {
            return;
        }
        origin[axis] = pos[axis] - margin;
    } else {
        t = margin + -136072;
        if (origin[axis] < pos[axis] + t) {
            return;
        }
        origin[axis] = pos[axis] + margin;
    }
    if (origin[0] + hi[0] > pos[0] + margin) {
        hi[0] = pos[0] + margin - origin[0];
    } else if (origin[0] + lo[0] < pos[0] - margin) {
        lo[0] = pos[0] - margin - origin[0];
    }
    if (origin[1] + hi[1] > pos[1] + margin) {
        hi[1] = pos[1] + margin - origin[1];
    }
    if (origin[1] + lo[1] < pos[1] - margin) {
        lo[1] = pos[1] - margin - origin[1];
    }
    if (origin[2] + hi[2] > pos[2] + margin) {
        hi[2] = pos[2] + margin - origin[2];
    }
    if (origin[2] + lo[2] < pos[2] - margin) {
        lo[2] = pos[2] - margin - origin[2];
    }
    slo[0] = lo[0] >> 3;
    slo[1] = lo[1] >> 3;
    slo[2] = lo[2] >> 3;
    shi[0] = hi[0] >> 3;
    shi[1] = hi[1] >> 3;
    shi[2] = hi[2] >> 3;
    shift = Cam_ObjectViewMatrix(origin, &identity, &view);
    if (shift < 0) {
        return;
    }
    view.t[0] >>= 3;
    view.t[1] >>= 3;
    view.t[2] >>= 3;
    SetRotMatrix(&view);
    SetTransMatrix(&view);
    switch (axis) {
        case 0:
        v[0] = slo[0];
        for (v[1] = slo[1]; v[1] <= shi[1]; v[1] += 0xABE) {
            g = D_80059AD8;
            for (v[2] = slo[2]; v[2] <= shi[2]; v[2] += 0xABE, g++) {
                z = RotTransPers(v, &st.sxy, &st.p, &st.p) << (shift + 2);
                if ((u32)(z - 1) < 0x3FFF) {
                    c = Gfx_ScaleColor(baseColor, (0x4000 - z) >> 2);
                    prim = D_80056B18;
                    st.color = c;
                    prim[1] = c;
                    if (v[2] != slo[2]) {
                        prim[2] = st.sxy;
                        prim[4] = st.lastSxy;
                        prim[1] = c;
                        prim[3] = st.lastColor;
                        prim[0] = 0x04000000;
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                    if (v[1] != slo[1]) {
                        {
                            u32 *q = D_80056B18;
                            q[2] = st.sxy;
                            q[4] = g->sxy;
                            q[1] = st.color;
                            q[3] = g->color;
                            q[0] = 0x04000000;
                        }
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                } else {
                    st.color = 0x52000000;
                }
                g->sxy = st.sxy;
                st.lastColor = g->color = col = st.color;
                st.lastSxy = sx = st.sxy;
            }
        }
        break;
        case 1:
        v[1] = slo[1];
        for (v[0] = slo[0]; v[0] <= shi[0]; v[0] += 0xABE) {
            g = D_80059AD8;
            for (v[2] = slo[2]; v[2] <= shi[2]; v[2] += 0xABE, g++) {
                z = RotTransPers(v, &st.sxy, &st.p, &st.p) << (shift + 2);
                if ((u32)(z - 1) < 0x3FFF) {
                    c = Gfx_ScaleColor(baseColor, (0x4000 - z) >> 2);
                    prim = D_80056B18;
                    st.color = c;
                    prim[1] = c;
                    if (v[2] != slo[2]) {
                        prim[2] = st.sxy;
                        prim[4] = st.lastSxy;
                        prim[1] = c;
                        prim[3] = st.lastColor;
                        prim[0] = 0x04000000;
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                    if (v[0] != slo[0]) {
                        {
                            u32 *q = D_80056B18;
                            q[2] = st.sxy;
                            q[4] = g->sxy;
                            q[1] = st.color;
                            q[3] = g->color;
                            q[0] = 0x04000000;
                        }
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                } else {
                    st.color = 0x52000000;
                }
                g->sxy = st.sxy;
                st.lastColor = g->color = col = st.color;
                st.lastSxy = sx = st.sxy;
            }
        }
        break;
        case 2:
        v[2] = slo[2];
        for (v[0] = slo[0]; v[0] <= shi[0]; v[0] += 0xABE) {
            g = D_80059AD8;
            for (v[1] = slo[1]; v[1] <= shi[1]; v[1] += 0xABE, g++) {
                z = RotTransPers(v, &st.sxy, &st.p, &st.p) << (shift + 2);
                if ((u32)(z - 1) < 0x3FFF) {
                    c = Gfx_ScaleColor(baseColor, (0x4000 - z) >> 2);
                    prim = D_80056B18;
                    st.color = c;
                    prim[1] = c;
                    if (v[1] != slo[1]) {
                        prim[2] = st.sxy;
                        prim[4] = st.lastSxy;
                        prim[1] = c;
                        prim[3] = st.lastColor;
                        prim[0] = 0x04000000;
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                    if (v[0] != slo[0]) {
                        {
                            u32 *q = D_80056B18;
                            q[2] = st.sxy;
                            q[4] = g->sxy;
                            q[1] = st.color;
                            q[3] = g->color;
                            q[0] = 0x04000000;
                        }
                        {
                            u32 *t = ((PrimHead *)&D_80056B18)->p;
                            ((Tag *)t)->addr = ((Tag *)ot)->addr;
                            ((Tag *)ot)->addr = (u32)t;
                            D_80056B18 = t + 5;
                        }
                    }
                } else {
                    st.color = 0x52000000;
                }
                g->sxy = st.sxy;
                st.lastColor = g->color = col = st.color;
                st.lastSxy = sx = st.sxy;
            }
        }
        break;
    }
}
