#include "common.h"
/** Borg_CreateLinkBeams @ 0x80105A80 (GAME.OVL) [confirmed]
 * Beam_FireFromShip from each even pod toward itself with color 0x2040FF for each live neighbor (max 6 beams in
 * 80120614), flag +8 |=0x500 and &=~0x20; only caller state 1 of UpdateBeamPhase.
 */

typedef struct { s32 a, b, c, d; } Quad;
typedef struct Beam { s32 pad0; s32 pad4; s32 flags; } Beam;
typedef struct Unit { u8 pad[0x14]; s32 pos; } Unit;
Beam *Beam_FireAtPoint(Unit *, Quad *, s32 *, s32, s32, s32, s32);
extern Quad D_8006CF38;
extern Unit *D_8011FDA0[];

void Borg_CreateLinkBeams(void)
{
  Quad color;
  Unit **base;
  Unit **src;
  Beam **dst;
  Beam *bm;
  s32 i;
  s32 n;
  s32 rgb;
  Beam **new_var;
  s32 mask;
  color = D_8006CF38;
  base = D_8011FDA0;
  i = 0;
  rgb = 0x2040FF;
  new_var = (Beam **) (((u8 *) base) + 0x874);
  src = base;
  dst = new_var;
  for (; i < 6; i++, src++)
  {
    if (!(i & 1))
    {
      n = i + 1;
      if (n >= 6)
      {
        n = 0;
        bm = 0;
      }
      if (((*src) != 0) && (base[n] != 0))
      {
        *dst = Beam_FireAtPoint(*src, &color, &(*src)->pos, -1, rgb, 0, 0);
        (*dst)->flags |= 0x100;
        (*dst)->flags |= 0x400;
        bm = *dst;
        n = bm->flags;
        dst++;
        do
        {
          mask = ~0x20;
        }
        while (0);
        n &= mask;
        bm->flags = n;
      }
      n = i - 1;
      if (n < 0)
      {
        n = 5;
      }
      if (((*src) != 0) && (base[n] != 0))
      {
        *dst = Beam_FireAtPoint(*src, &color, &(*src)->pos, -1, rgb, 0, 0);
        (*dst)->flags |= 0x100;
        (*dst)->flags |= 0x400;
        bm = *dst;
        n = bm->flags;
        dst++;
        do
        {
          mask = ~0x20;
        }
        while (0);
        n &= mask;
        bm->flags = n;
      }
    }
  }

}
