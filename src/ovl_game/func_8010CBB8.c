/** Fx_SpawnDebrisPiece @ 0x8010CBB8 (GAME.OVL) [confirmed]
 * Param (obj, vel*, pos*, scale). Callers: Fx_SpawnDebrisPieces, Fx_SpawnHitDebris. vel<<6, model =
 * 8011A1A0[xorshift(0x8005695C)%6]; if the entry is 0 returns NULL (table filled at runtime), otherwise
 * Fx_SpawnDebris(pos, vel, model, trailFlag 0, alt 0, mode 0, scale-1, obj) and life = 0x5A (90 frames). No
 * trail color, so model only.
 */
#include "common.h"

extern s16 *Fx_SpawnDebris(s32, s32 *, s16, s32, s32, s32, s16, s32);
extern s16 D_8011A1A0[];
extern s32 g_RandomSeed;

s16 *Fx_SpawnDebrisPiece(s32 arg0, s32 *arg1, s32 arg2, s32 arg3)
{
  s32 vec[6];
  s32 seed;
  s32 mixed;
  unsigned int kind;
  s16 *debris;
  s32 negSeed;
  s32 copy;
  s16 idx;

  vec[0] = arg1[0] << 6;
  seed = g_RandomSeed;
  vec[1] = arg1[1] << 6;
  negSeed = -seed;
  vec[2] = arg1[2] << 6;
  mixed = (negSeed >> 3) ^ (seed << 5);
  idx = (mixed & 0x7FFFFFFF) % 6;
  kind = D_8011A1A0[idx];
  g_RandomSeed = mixed;
  /* three identical branches: the inner pair disappears already at the first jump pass (its test does not count), the
     outer test only after reload. Until then idx gets a second use (sll16/sra16/sll1 remain) and
     arg0 one extra reference (t1 before arg2). The seed store outside the branches keeps mixed local:
     local-alloc ties -seed, >>3 and mixed to a2. idx reassigned in the branches keeps the extension at the call. */
  if ((copy = idx) + arg0)
    idx = kind;
  else if (negSeed)
    idx = kind;
  else
    idx = kind;
  if (kind != 0)
  {
    kind = arg0;
    arg3--;
    debris = Fx_SpawnDebris(arg2, vec, idx, 0, 0, 0, arg3, kind);
    *debris = 0x5A;
    return debris;
  }
  return 0;
}
