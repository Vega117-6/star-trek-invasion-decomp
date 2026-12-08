#include "common.h"
/** Fx_DrawGlows @ 0x80026C24 (SLUS_009.24) [confirmed]
 * for each of the 10 slots of 0x3C at 0x8005B960 (counter 0x8005BBB8): waits +0x38 (15) frames, then size +0xC
 * grows by +0x10 (0x41A) up to +0x14 (0x1E00), holds for +0x16 (11) frames, reverses (decrease 2.5 times faster)
 * and frees at size<=0; projects with RotTransPers (point reduced with shift, discarded if depth<=500 or flag);
 * Color_StepFade on the colour at +0x1C for +0x36 steps; two semi-transparent POLY_FT4 (0x2E) at depth 800000
 * (decimal printed by Ghidra): sprite 0x8005BBD0 (index 0xE3, half width size>>8, height 3/4, colour >>9) and
 * image index 0x120 of the table *0x80056B68 (offset 0x1200; half width 200/256, height 240/256 of size>>8,
 * colour >>8); not protected by viewport (with two players it animates twice); called from Game_Main
 * (0x80058E0C==0).
 */

typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR;
typedef struct { s16 vx, vy; } DVECTOR;
typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { u8 pad[8]; s32 x, y, z; } Camera;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u16 uv0;
    u16 clut;
    s16 x1, y1;
    u16 uv1;
    u16 tpage;
    s16 x2, y2;
    u16 uv2;
    u16 pad1;
    s16 x3, y3;
    u16 uv3;
    u16 pad2;
} PolyFT4;

typedef struct {
    u16 tex;
    u16 v;
    s16 width;
    s16 height;
    u16 clutX;
    s16 clutY;
    u16 padC;
    u16 padE;
} SpriteDef;

typedef struct {
    s32 x, y, z;
    s32 size;
    s32 vel;
    s16 maxSize;
    s16 holdTime;
    s16 timer;
    s16 active;
    s32 r, g, b;
    u8 pad28[0xE];
    s16 fade;
    s16 delay;
    s16 pad3A;
} Glow;

typedef struct {
    Glow glows[10];
    s32 count[1];
} GlowPool;

extern GlowPool D_8005B960;
extern MATRIX D_8005B400;
extern Camera *g_CurrentCamera;
extern struct { PolyFT4 *ptr; } D_80056B18;
extern SpriteDef *D_80056B68;
extern s32 D_8005BBD8[];

void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
s32 RotTransPers(SVECTOR *v, DVECTOR *sxy, s32 *p, s32 *flag);
void Gfx_AddPrimByDepth(s32 z, void *prim);
void Color_StepFade(void *c);

#define PTRW (*(PolyFT4 **) &D_80056B18)

void Fx_DrawGlows(void)
{
  VECTOR d;
  SVECTOR sv;
  DVECTOR sxy;
  s32 p;
  s32 flag;
  s32 bits;
  s32 i;
  s32 w;
  s32 h;
  s32 color;
  Camera *cam;
  PolyFT4 *prim;
  SpriteDef *spr;
  Glow *g;
  u16 tex;
  u16 f;
  u16 cx;
  s32 sw;
  s32 sh;
  s32 cy;
  s32 u0;
  s32 u1;
  s32 v0;
  s32 v1;
  s32 *tp;
  s32 sz;
  s32 k9;
  s32 k2E;
  if (D_8005B960.count[0] == 0)
  {
    return;
  }
  D_8005B400.t[0] = 0;
  D_8005B400.t[1] = 0;
  D_8005B400.t[2] = 0;
  SetRotMatrix(&D_8005B400);
  SetTransMatrix(&D_8005B400);
  g = D_8005B960.glows;
  i = 0;
  tp = D_8005BBD8;
  k9 = 9;
  k2E = 0x2E;
  for (; i < 10; g++, i++)
  {
    if (g->active == 0)
    {
      continue;
    }
    if (g->delay != 0)
    {
      g->delay--;
      continue;
    }
    if (g->timer != 0)
    {
      if ((--g->timer) <= 0)
      {
        g->vel = -((g->vel << 1) >> 1);
      }
    }
    else
    {
      g->size += g->vel;
      if (g->vel < 0)
      {
        g->size += (g->vel * 3) >> 1;
      }
      if (g->size <= 0)
      {
        g->active = 0;
        D_8005B960.count[0]--;
        continue;
      }
      if (g->size >= g->maxSize)
      {
        g->timer = g->holdTime;
      }
    }
    cam = g_CurrentCamera;
    d.vx = g->x - cam->x;
    d.vy = g->y - cam->y;
    d.vz = g->z - cam->z;
    bits = (__builtin_abs(d.vx) | __builtin_abs(d.vy)) | __builtin_abs(d.vz);
    w = 0;
    for (bits >>= 14; bits != 0; bits >>= 1)
    {
      w++;
    }

    sv.vx = d.vx >> w;
    sv.vy = d.vy >> w;
    sv.vz = d.vz >> w;
    if ((RotTransPers(&sv, &sxy, &p, &flag) << (w + 2)) <= 500)
    {
      continue;
    }
    if (flag & 0xFFFF0000)
    {
      continue;
    }
    if (g->fade != 0)
    {
      spr = (SpriteDef *) (&g->r);
      Color_StepFade(spr);
      g->fade--;
    }
    {
      s32 b;
      s32 gg;
      s32 r;
      prim = D_80056B18.ptr;
      r = g->r;
      gg = g->g;
      b = g->b;
      w = g->size >> 8;
      D_80056B18.ptr = prim + 1;
      prim->uv0 = tp[0];
      sz = tp[1];
      prim->uv1 = sz;
      prim->uv2 = tp[2];
      prim->uv3 = tp[3];
      prim->clut = tp[-1];
      prim->tpage = tp[-2];
      color = ((r >> 9) + ((gg >> 9) << 8)) + ((b >> 9) << 16);
      h = (w * 3) >> 2;
      prim->x0 = sxy.vx - w;
      prim->y0 = sxy.vy - h;
      prim->x1 = sxy.vx + w;
      prim->y1 = sxy.vy - h;
      prim->x2 = sxy.vx - w;
      prim->y2 = sxy.vy + h;
      prim->x3 = sxy.vx + w;
      prim->y3 = sxy.vy + h;
      *((s32 *) (&prim->r0)) = color;
      *(((u8 *) prim) + 3) = k9;
      prim->code = k2E;
      Gfx_AddPrimByDepth(800000, prim);
    }
    {
      s32 r;
      s32 gg;
      s32 b;
      s32 ta;
      s32 t;
      r = g->r;
      prim = PTRW;
      spr = D_80056B68;
      tex = spr[288].tex;
      gg = g->g;
      ta = tex & 0x3F;
      b = g->b;
      f = spr[288].v;
      v0 = f & 0xFF;
      sw = spr[288].width;
      sh = spr[288].height;
      cy = spr[288].clutY;
      sz = g->size;
      t = v0 - 1;
      v1 = t + sh;
      u0 = ta << 2;
      w = sz >> 8;
      h = (w * 240) >> 8;
      PTRW = prim + 1;
      cx = spr[288].clutX;
      u1 = (u0 + (sw << 2)) - 1;
      w = (w * 200) >> 8;
      *((u16 *) (((u8 *) prim) + 12)) = u0 + (v0 << 8);
      prim->uv1 = u1 + (v0 << 8);
      prim->uv2 = u0 + (v1 << 8);
      prim->uv3 = u1 + (v1 << 8);
      prim->clut = (cy << 6) | ((cx >> 4) & 0x3F);
      prim->tpage = (((((0 & 3) << 7) | ((1 & 3) << 5)) | ((f >> 4) & 0x10)) | ((tex & 0x3FF) >> 6)) | ((f & 0x200) << 2);
      color = ((r >> 8) + ((gg >> 8) << 8)) + ((b >> 8) << 16);
      prim->x0 = sxy.vx - w;
      prim->y0 = sxy.vy - h;
      prim->x1 = sxy.vx + w;
      prim->y1 = sxy.vy - h;
      prim->x2 = sxy.vx - w;
      prim->y2 = sxy.vy + h;
      prim->x3 = sxy.vx + w;
      prim->y3 = sxy.vy + h;
      *((s32 *) (&prim->r0)) = color;
      *(((u8 *) prim) + 3) = k9;
      prim->code = k2E;
      Gfx_AddPrimByDepth(800000, prim);
    }
  }

}
