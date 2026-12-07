/** Tractor_DrawBeamStrip @ 0x8008CCD8 (GAME.OVL) [confirmed]
 * Draws with Gfx_DrawWorldQuadSubdivided two side strips and animated stripes (short offsets +0x44/+0x54, speed
 * +0x64, colors +0x14..); tints the target (DAT_80056964 0x803080, or 0x308030 if source +0xfc&0x4000) and calls
 * its draw param_3[3]; called by Ai_UpdateCaptureBeam, Tractor_DrawShipLink and UpdateLink.
 */
#include "common.h"

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct Obj {
    u8 pad0[0xC];
    s8 visible;
    u8 padD[0xFC - 0xD];
    s32 flags;
    u8 pad100[0x110 - 0x100];
    s16 velX;
    u8 pad112[4];
    s16 velY;
    u8 pad118[4];
    s16 velZ;
} Obj;

typedef struct Camera {
    u8 pad0[8];
    s32 x, y, z;
    u8 pad14[0x98 - 0x14];
    s16 mode;
} Camera;

typedef struct BeamStrip {
    Obj *owner;
    Obj *target;
    void (*update)(Obj *);
    void (*draw)(Obj *);
    s32 color;
    s32 colors[12];
    s16 lo[8];
    s16 hi[8];
    s16 speed[8];
    s32 pad74;
    s16 width;
    s16 halfWidth;
    s16 step;
    s16 steps;
    s16 mode;
    s16 thickness;
    s16 shift;
    s16 count;
} BeamStrip;

extern Camera *g_CurrentCamera;
extern s32 g_FrameCounter;
extern s32 D_80056964;
extern s16 D_80058DCC;

void Math_CopyVector(VECTOR *src, VECTOR *dst);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
void OuterProduct12(VECTOR *a, VECTOR *b, VECTOR *out);
s32 Math_DotProduct(VECTOR *a, VECTOR *b);
s32 rsin(s32 a);
int abs(int x);
void Gfx_DrawFullscreenTile(s32 a, s32 b, s32 c);
s32 Gfx_ScaleColor(s32 color, s32 scale);
void Gfx_DrawWorldQuadSubdivided(VECTOR *a, VECTOR *b, VECTOR *c, VECTOR *d, s32 width,
                                 s32 c0, s32 c1, s32 c2, s32 c3, s32 e, s32 f);

void Tractor_DrawBeamStrip(VECTOR *from, VECTOR *to, BeamStrip *s, s32 flag) {
    VECTOR dir;
    VECTOR view;
    VECTOR side;
    VECTOR delta;
    VECTOR mid;
    VECTOR p80;
    VECTOR p90;
    VECTOR pA0;
    VECTOR pB0;
    VECTOR pC0;
    VECTOR pD0;
    VECTOR base;
    s32 width;
    s32 dot;
    s32 scale;
    s32 color;
    s32 c;
    s32 t;
    s32 i;
    s32 tile;
    s32 x0, y0, z0, x1, y1, z1;

    Math_CopyVector(to, &base);
    dir.vx = from->vx - base.vx;
    dir.vy = from->vy - base.vy;
    dir.vz = from->vz - base.vz;
    Math_NormalizeVector(&dir, &dir);
    scale = 0;
    if ((s->target->flags & 0x60000) && g_CurrentCamera->mode != 1) {
        base.vx += (s->target->velX * 375) >> 9;
        base.vy += (s->target->velY * 375) >> 9;
        base.vz += (s->target->velZ * 375) >> 9;
        base.vx += (dir.vx * 500) >> 12;
        base.vy += (dir.vy * 500) >> 12;
        base.vz += (dir.vz * 500) >> 12;
        Gfx_DrawFullscreenTile(0, ((rsin(g_FrameCounter << 6) >> 7) >= 0 ? (rsin(g_FrameCounter << 6) >> 7) : -(rsin(g_FrameCounter << 6) >> 7)) + 32, 0);
    }
    if (s->target->visible != 0) {
        if (flag != 0 && s->mode == 1) {
            if (s->owner->flags & 0x4000) {
                D_80056964 = 0x308030;
            } else {
                D_80056964 = 0x803080;
            }
        }
        s->draw(s->target);
        D_80056964 = 0;
    }
    view.vx = from->vx - g_CurrentCamera->x;
    view.vy = from->vy - g_CurrentCamera->y;
    view.vz = from->vz - g_CurrentCamera->z;
    Math_NormalizeVector(&view, &view);
    OuterProduct12(&dir, &view, &side);
    Math_NormalizeVector(&side, &side);
    x0 = (side.vx * s->width) >> 12;
    p80.vx = -x0;
    y0 = (side.vy * s->width) >> 12;
    p80.vy = -y0;
    z0 = (side.vz * s->width) >> 12;
    p80.vz = -z0;
    x1 = (side.vx * s->halfWidth) >> 12;
    pA0.vx = -x1;
    y1 = (side.vy * s->halfWidth) >> 12;
    pA0.vy = -y1;
    z1 = (side.vz * s->halfWidth) >> 12;
    pA0.vz = -z1;
    p90.vx = x0;
    p90.vy = y0;
    p90.vz = z0;
    pB0.vx = x1;
    pB0.vy = y1;
    pB0.vz = z1;
    p80.vx += from->vx;
    p80.vy += from->vy;
    p80.vz += from->vz;
    p90.vx += from->vx;
    p90.vy += from->vy;
    p90.vz += from->vz;
    pA0.vx += base.vx;
    pA0.vy += base.vy;
    pA0.vz += base.vz;
    pB0.vx += base.vx;
    pB0.vy += base.vy;
    pB0.vz += base.vz;
    width = s->thickness;
    view.vx = s->target->velX;
    view.vy = s->target->velY;
    view.vz = s->target->velZ;
    dot = Math_DotProduct(&view, &dir);
    if (dot < 1500) {
        width += s->thickness >> 1;
    }
    if (dot < 0) {
        width += s->thickness >> 1;
    }
    if (dot < -1500) {
        width += s->thickness >> 1;
    }
    color = s->color;
    if (s->target->flags & 0x60000) {
        if (g_CurrentCamera->mode != 1) {
            if (dot < 0) {
                t = abs(dot);
                scale = t;
                if (t >= 0x800) {
                    return;
                }
                scale = 0x1000 - t * 2;
                color = Gfx_ScaleColor(color, scale);
            }
        }
    }
    Gfx_DrawWorldQuadSubdivided(&pA0, &base, &p80, from, width, 0, color, 0, color, 0, 1);
    Gfx_DrawWorldQuadSubdivided(&base, &pB0, from, &p90, width, color, 0, color, 0, 0, 1);
    delta.vx = (base.vx - from->vx) >> s->shift;
    delta.vy = (base.vy - from->vy) >> s->shift;
    delta.vz = (base.vz - from->vz) >> s->shift;
    mid.vx = base.vx + delta.vx;
    mid.vy = base.vy + delta.vy;
    mid.vz = base.vz + delta.vz;
    p80.vx = pA0.vx;
    p80.vy = pA0.vy;
    p80.vz = pA0.vz;
    p90.vx = pB0.vx;
    p90.vy = pB0.vy;
    p90.vz = pB0.vz;
    Gfx_DrawWorldQuadSubdivided(&p80, &base, &mid, &mid, 2, 0, color, 0, 0, 0, 1);
    Gfx_DrawWorldQuadSubdivided(&base, &p90, &mid, &mid, 2, color, 0, 0, 0, 0, 1);
    for (i = 0; i < s->count; i++) {
        t = s->lo[i];
        if (s->step != s->steps) {
            t = s->step * t / s->steps;
        }
        pA0.vx = (side.vx * t) >> 12;
        pA0.vy = (side.vy * t) >> 12;
        pA0.vz = (side.vz * t) >> 12;
        pA0.vx += base.vx;
        pA0.vy += base.vy;
        pA0.vz += base.vz;
        t += t >> s->shift;
        pC0.vx = (side.vx * t) >> 12;
        pC0.vy = (side.vy * t) >> 12;
        pC0.vz = (side.vz * t) >> 12;
        pC0.vx += mid.vx;
        pC0.vy += mid.vy;
        pC0.vz += mid.vz;
        t = s->hi[i];
        if (s->step != s->steps) {
            t = s->step * t / s->steps;
        }
        pB0.vx = (side.vx * t) >> 12;
        pB0.vy = (side.vy * t) >> 12;
        pB0.vz = (side.vz * t) >> 12;
        pB0.vx += base.vx;
        pB0.vy += base.vy;
        pB0.vz += base.vz;
        t += t >> 2;
        pD0.vx = (side.vx * t) >> 12;
        pD0.vy = (side.vy * t) >> 12;
        pD0.vz = (side.vz * t) >> 12;
        pD0.vx += mid.vx;
        pD0.vy += mid.vy;
        pD0.vz += mid.vz;
        c = s->colors[i];
        if (s->target->flags & 0x60000) {
            if (g_CurrentCamera->mode != 1) {
                if (dot < 0) {
                    c = Gfx_ScaleColor(c, scale);
                }
            }
        }
        Gfx_DrawWorldQuadSubdivided(&pA0, &pB0, from, from, width, c, 0, 0, 0, 0, 0);
        Gfx_DrawWorldQuadSubdivided(&pA0, &pB0, &pC0, &pD0, 2, c, c, 0, 0, 0, 1);
        if (D_80058DCC == 0) {
            s->lo[i] += s->speed[i];
            s->hi[i] += s->speed[i];
            if (s->lo[i] <= -s->halfWidth || s->hi[i] >= s->halfWidth) {
                s->speed[i] = -s->speed[i];
            }
        }
    }
}
