/** Fx_InitShockwaveParticle @ 0x800922B4 (GAME.OVL) [confirmed]
 * Verified: particle of 0x24 bytes: position = ship (+0x14..), velocity +0x10/+0x14/+0x18 from rotated vector
 * (random Y rotation 0..0xFFF of ship matrix, then X Rand(-param_4,param_4)) for amplitude
 * Math_RandRangeSigned(14000,24000)>>12, color +0xC = (param_3 & 0xFFFFFF)|0x52000000, short life +0x20 =
 * (rand&0x3F)+0x3C = 60..123. Only for non-'d' ships. Called by Fx_UpdateShockwave.
 */
#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct { Vec3 pos; s32 color; s32 vx, vy, vz; s32 pad1C; s16 life; } ShockParticle;
typedef struct { u8 pad[0x14]; Vec3 pos; } ShockSource;
extern s32 g_RandomSeed;
extern s32 Math_RandRangeSigned(s32 lo, s32 hi);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern void Math_RotateMatrixY(void *src, void *dst, s32 angle);
extern void Math_RotateMatrixX(void *src, void *dst, s32 angle);
void Fx_InitShockwaveParticle(ShockParticle *p, ShockSource *src, s32 color, s32 spread)
{
  s16 m[16];
  s32 col;
  s32 speed;
  s32 s;
  s32 t;
  s32 prod;
  col = color & 0xFFFFFF;
  p->pos.x = src->pos.x;
  p->pos.y = src->pos.y;
  p->pos.z = src->pos.z;
  col += 0x52000000;
  speed = Math_RandRangeSigned(0x36B0, 0x5DC0);
  g_RandomSeed = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
  Math_RotateMatrixY(((u8 *) src) + 0x10C, m, g_RandomSeed & 0xFFF);
  Math_RotateMatrixX(m, m, Math_RandRange(-spread, spread));
  p->vx = (m[2] * speed) >> 12;
  p->vy = (m[5] * speed) >> 12;
  t = m[8];
  do
  {
  }
  while (0);
  s = g_RandomSeed;
  prod = t * speed;
  p->color = col;
  do
  {
  }
  while (0);
  g_RandomSeed = ((-s) >> 3) ^ (s << 5);
  p->life = (g_RandomSeed & 0x3F) + 0x3C;
  do
  {
  }
  while (0);
  p->vz = prod >> 12;
}
