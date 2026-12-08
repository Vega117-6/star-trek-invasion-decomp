#include "common.h"
/** Tractor_DrawBeam @ 0x800E1334 (GAME.OVL) [confirmed]
 * Draws the tractor cone between two points with Gfx_DrawWorldQuadSubdivided (color 0x600060, 9 strips from
 * +0x8c/+0x9e bouncing at +-0x1003 with step +0xb0, colors +0x68), lateral width from OuterProduct12; length
 * scaled by +0x58*2000.
 */

typedef struct {
    s32 x, y, z, pad;
} Vec;

typedef struct {
    u8 pad0[0xFC];
    s32 flags;
} BeamOwner;

typedef struct {
    u8 pad0[0x4];
    BeamOwner *owner;
    u8 pad8[0x10];
    s32 wide;
    u8 pad1C[0x3C];
    s32 scale;
    u8 pad5C[0xC];
    s32 colors[9];
    s16 startPhase[9];
    s16 endPhase[9];
    s16 phaseSpeed[9];
} Beam;

typedef struct {
    u8 pad0[0x8];
    s32 x, y, z;
    u8 pad14[0x84];
    s16 mode;
} Camera;

typedef struct {
    u8 pad0[0xF4];
    s16 unkF4;
    u8 padF6[0x12];
    s16 unk108;
    u8 pad10A[0xB6];
} PlayerState;

void Math_NormalizeVector(Vec *in, Vec *out);
s32 Math_DotProduct(Vec *a, Vec *b);
void OuterProduct12(Vec *a, Vec *b, Vec *out);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
void Gfx_DrawWorldQuadSubdivided(Vec *a, Vec *b, Vec *c, Vec *d, s32 mode, s32 c0, s32 c1, s32 c2, s32 c3, s32 depth, s32 n);

extern Camera *g_CurrentCamera;
extern s16 D_80058DCC;
extern PlayerState D_8005BF68;

void Tractor_DrawBeam(Beam *beam, Vec *from, Vec *to, s32 width, s32 spread)
{
  Vec dir;
  Vec view;
  Vec normal;
  Vec sideA;
  Vec sideB;
  Vec tipA;
  Vec tipB;
  Vec mid;
  Vec edgeA;
  Vec edgeB;
  PlayerState *player;
  s32 dot;
  s32 mode;
  s32 mult;
  s32 scale;
  s32 dx;
  s32 dy;
  s32 dz;
  s32 dist;
  s32 len;
  s32 half;
  s32 prod;
  s32 farLen;
  s32 t;
  s32 tx;
  s32 ty;
  s32 tz;
  s32 ux;
  s32 uy;
  s32 uz;
  s32 vx;
  s32 vy;
  s32 vz;
  s32 i;
  s32 color;
  s32 midProduct;
  s32 fx;
  dir.x = from->x - to->x;
  dir.y = from->y - to->y;
  dir.z = from->z - to->z;
  Math_NormalizeVector(&dir, &dir);
  view.x = from->x - (fx = g_CurrentCamera->x);
  view.y = from->y - g_CurrentCamera->y;
  view.z = from->z - g_CurrentCamera->z;
  Math_NormalizeVector(&view, &view);
  dot = Math_DotProduct(&dir, &view);
  player = &D_8005BF68;
  if (beam->owner->flags & 0x20000)
  {
    player = player - 1;
  }
  if ((player->unk108 != 0) || (player->unkF4 != 0))
  {
    mode = 12;
  }
  else
  {
    mode = 9;
    if (g_CurrentCamera->mode == 0)
    {
      mode = 10;
    }
  }
  OuterProduct12(&dir, &view, &normal);
  Math_NormalizeVector(&normal, &normal);
  mult = 5;
  if (beam->wide != 0)
  {
    mult = 14;
  }
  scale = beam->scale * 2000;
  dx = from->x - to->x;
  if (dx < 0)
  {
    dx = to->x - from->x;
  }
  dy = from->y - to->y;
  if (dy < 0)
  {
    dy = to->y - from->y;
  }
  dz = from->z - to->z;
  if (dz < 0)
  {
    dz = to->z - from->z;
  }
  dist = Math_ApproxDistance3(dx, dy, dz);
  len = (prod = dist * spread) / scale;
  fx = from->x;
  prod = to->x;
  mid.x = (mult * (prod - fx)) >> 4;
  mid.y = (mult * (to->y - from->y)) >> 4;
  mid.z = (mult * (to->z - from->z)) >> 4;
  half = (mult * len) >> 4;
  tx = (normal.x * width) >> 12;
  ty = (normal.y * width) >> 12;
  tz = (normal.z * width) >> 12;
  farLen = (mult * dist) >> 4;
  mid.x += from->x;
  mid.y += from->y;
  mid.z += from->z;
  sideA.x = -tx;
  sideA.y = -ty;
  sideA.z = -tz;
  sideB.x = tx;
  sideB.y = ty;
  sideB.z = tz;
  sideA.x += from->x;
  sideA.y += from->y;
  sideA.z += from->z;
  uy = (normal.z * half) >> 12;
  ;
  sideB.x += from->x;
  ux = (normal.x * half) >> 12;
  sideB.y += from->y;
  sideB.z += from->z;
  edgeA.x = -ux;
  edgeB.y = (normal.y * half) >> 12;
  edgeB.x = ux;
  edgeA.z = -uy;
  edgeA.y = -((normal.y * half) >> 12);
  edgeB.z = uy;
  edgeA.z += mid.z;
  edgeA.x += mid.x;
  edgeA.y += mid.y;
  edgeB.x += mid.x;
  edgeB.y += mid.y;
  edgeB.z += mid.z;
  Gfx_DrawWorldQuadSubdivided(&edgeA, &mid, &sideA, from, mode, 0, 0x600060, 0, 0x600060, 4000, 1);
  Gfx_DrawWorldQuadSubdivided(&mid, &edgeB, from, &sideB, mode, 0x600060, 0, 0x600060, 0, 4000, 1);
  if (dot < 0)
  {
    vx = (normal.x * len) >> 12;
    vy = (normal.y * len) >> 12;
    vz = (normal.z * len) >> 12;
    tipA.x = -vx;
    tipA.y = -vy;
    tipA.z = -vz;
    tipB.x = vx;
    tipB.y = vy;
    tipB.z = vz;
    tipA.x += to->x;
    tipA.y += to->y;
    tipA.z += to->z;
    tipB.x += to->x;
    tipB.y += to->y;
    tipB.z += to->z;
    Gfx_DrawWorldQuadSubdivided(to, to, &edgeA, &mid, 2, 0, 0, 0, 0x600060, 0, 1);
    Gfx_DrawWorldQuadSubdivided(to, to, &mid, &edgeB, 2, 0, 0, 0x600060, 0, 0, 1);
  }
  for (i = 0; i < 9; i++)
  {
    t = (farLen * beam->startPhase[i]) / scale;
    edgeA.x = (normal.x * t) >> 12;
    edgeA.y = (normal.y * t) >> 12;
    edgeA.z = (normal.z * t) >> 12;
    edgeA.x += mid.x;
    edgeA.y += mid.y;
    edgeA.z += mid.z;
    t = (dist * beam->startPhase[i]) / scale;
    tipA.x = (normal.x * t) >> 12;
    tipA.y = (normal.y * t) >> 12;
    tipA.z = (normal.z * t) >> 12;
    tipA.x += to->x;
    tipA.y += to->y;
    tipA.z += to->z;
    t = (farLen * beam->endPhase[i]) / scale;
    edgeB.x = (normal.x * t) >> 12;
    edgeB.y = (normal.y * t) >> 12;
    edgeB.z = (normal.z * t) >> 12;
    edgeB.x += mid.x;
    edgeB.y += mid.y;
    edgeB.z += mid.z;
    t = (dist * beam->endPhase[i]) / scale;
    tipB.x = (normal.x * t) >> 12;
    tipB.y = (normal.y * t) >> 12;
    tipB.z = (normal.z * t) >> 12;
    tipB.x += to->x;
    tipB.y += to->y;
    tipB.z += to->z;
    color = beam->colors[i];
    Gfx_DrawWorldQuadSubdivided(&edgeA, &edgeB, from, from, mode, color, color, color, color, 4000, 1);
    Gfx_DrawWorldQuadSubdivided(&edgeA, &edgeB, &tipA, &tipB, 2, color, color, 0, 0, 0, 1);
    if (D_80058DCC == 0)
    {
      beam->startPhase[i] += beam->phaseSpeed[i];
      beam->endPhase[i] += beam->phaseSpeed[i];
      if ((beam->startPhase[i] < (-0x1003)) || (beam->endPhase[i] > 0x1003))
      {
        beam->phaseSpeed[i] = -beam->phaseSpeed[i];
      }
    }
  }

}
