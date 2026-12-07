/** Frontend_BuildSphereTables @ 0x8008E08C (FRONTEND.OVL) [confirmed]
 * Partly read: 15x15 table of sphere points with rsin/rcos in 0x80069040 and 37 colors/primitive codes in
 * 0x80066F18; called from Frontend_InitMathTables.
 */
#include "common.h"

typedef struct SpherePoint {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SpherePoint;

extern u8 D_80059AD8[];
extern void *D_80056BF8;
extern void *D_80056BFC;
extern SpherePoint D_80069040[];
typedef struct Color8 { u8 r, g, b, a, c0, c1, c2, c3; } Color8;
extern Color8 D_80066F18[];

s32 rcos(s32);
s32 rsin(s32);

void Frontend_BuildSphereTables(void)
{
  s32 i;
  s32 j;
  s32 row;
  s32 k;
  s32 off;
  s32 d;
  s32 v;
  s32 c;
  s32 angle;
  s32 angle2;
  s32 sinv;
  s32 cosv;
  SpherePoint *pt;
  s32 base;
  u8 *p;
  s32 c52;
  s32 two;
  s32 c3e;
  i = 0;
  D_80056BFC = D_80059AD8;
  D_80056BF8 = D_80059AD8 + 0x390;
  do
  {
    j = 0;
    angle = (i << 11) / 14;
    cosv = rcos(angle);
    sinv = rsin(angle);
    do
    {
      angle2 = ((j << 12) / 14) & 0xFFF;
      pt = &D_80069040[(3 * (i * 5)) + j];
      pt->x = (rsin(angle2) * sinv) >> 12;
      pt->y = ((-rcos(angle2)) * sinv) >> 12;
      j++;
      pt->z = cosv;
    }
    while (j < 15);
    i++;
  }
  while (i < 15);
  k = 0;
  two = 2;
  c52 = 0x52;
  c3e = 0x3E;
  p = &D_80066F18[0].c0;
  off = 0;
color_loop:
  {
    d = k - 0x12;
    v = __builtin_abs(d);
    if (v < 3)
    {
      c = (two - v) * 75;
      ((Color8 *)((u8 *)D_80066F18 + off))->r = c;
      ((Color8 *)((u8 *)D_80066F18 + off))->g = c;
      ((Color8 *)((u8 *)D_80066F18 + off))->b = c;
    }
    else
    {
      ((Color8 *)((u8 *)D_80066F18 + off))->r = 0;
      ((Color8 *)((u8 *)D_80066F18 + off))->g = 0;
      ((Color8 *)((u8 *)D_80066F18 + off))->b = 0;
    }
    do { ((Color8 *)((u8 *)D_80066F18 + off))->a = c52; } while (0);
    d = k - 0x11;
    v = __builtin_abs(d);
    if (k < 0x11)
    {
      c = 150;
      ((Color8 *)((u8 *)D_80066F18 + off))->c0 = c / 5;
      ((Color8 *)((u8 *)D_80066F18 + off))->c1 = c / 3;
      ((Color8 *)((u8 *)D_80066F18 + off))->c2 = c;
      ((Color8 *)((u8 *)D_80066F18 + off))->c3 = c3e;
    }
    else
      if (v < 3)
    {
      c = (two - v) * 75;
      ((Color8 *)((u8 *)D_80066F18 + off))->c2 = c;
      ((Color8 *)((u8 *)D_80066F18 + off))->c3 = c3e;
      ((Color8 *)((u8 *)D_80066F18 + off))->c0 = c / 5;
      ((Color8 *)((u8 *)D_80066F18 + off))->c1 = c / 3;
    }
    else
    {
      *((s32 *) p) = 0x3E000000;
    }
    p += 8;
    off += 8;
    k++;
  }
  if (k < 0x25) goto color_loop;
}
