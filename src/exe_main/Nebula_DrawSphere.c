/** Nebula_DrawSphere @ 0x8002FB08 (SLUS_009.24) [confirmed]
 * Verified: animated nebula variant (0x8005FA4A==1), called only from Sky_Draw. MulMatrix0(camera 0x8005B400 x
 * 0x8005D904), Gte_TransformVertices of rows 0x8005FA4C..0x8005FA4E only (groups = ((end-start+1)*32/3+1)). For
 * each quad with flag!=0 (D900+0x7380+row*32+col) and vertex SZ > cam[0xAC]*0x4AB>>11, emits an opaque POLY_G4
 * (tag 0x38, len 8, advances 9 words = 0x24 bytes) with colours from the current buffer D900+0x6300 (4 corners,
 * +0x20 words for the row below, column wrap) and XY from the GTE, inserted into OT+0x3068. Rows from 0x8005FA4C
 * to 0x8005FA4E-1 (the max row is not included: possible off-by-one, hypothesis). If 0x8005FA84==0 interpolates
 * colours between key frames in buffer 0x8005D900: 8.8 u16 accumulators at +0x4A40/+0x5280/+0x5AC0 (R,G,B),
 * deltas at +frame*0x840 (+0, +0x18C0, +0x3180), keys every 0x14A0 bytes from +0x77A0+n*0x14A0 (max 3), counter
 * +0xB580, duration +0xB582, index +0xB584, count +0xB586. On expiry copies the next key into the current
 * colours and zeroes the accumulators. The buffer is allocated by Nebula_LoadFrames/LoadBlended (another batch).
 */
#include "common.h"

typedef struct {
    u16 deltaR[3][1056];
    u16 deltaG[3][1056];
    u16 deltaB[3][1056];
    u16 accR[1056];
    u16 accG[1056];
    u16 accB[1056];
    u32 colors[1056];
    u8 flags[1056];
    u32 frames[3][1320];
    s16 tick;
    s16 tickMax;
    s16 key;
    s16 keyCount;
} NebulaHeap;

typedef struct {
    NebulaHeap *heap;
    u8 mat[0x2148];
    s16 rowStart;
    s16 rowEnd;
    u8 pad[0x34];
    s16 frozen;
} NebulaGlobals;

typedef struct {
    u32 addr:24;
    u32 len:8;
    u32 rgb0;
    u32 xy0;
    u32 rgb1;
    u32 xy1;
    u32 rgb2;
    u32 xy2;
    u32 rgb3;
    u32 xy3;
} PolyG4;

typedef struct { u32 addr:24; u32 len:8; } PTag;
extern NebulaGlobals D_8005D900;
extern s16 D_8005FA84;
extern PolyG4 *D_80056B18;
extern u8 *D_80056B1C;
extern u8 *D_80058C98;
extern u32 D_80059AD8[];
extern s16 D_8005AB70[];
extern s16 D_8005AB72;
extern s32 D_8005B414[];
extern s32 D_8005B418;
extern s32 D_8005B41C;

void MulMatrix0(void *a, void *b, void *c);
void SetRotMatrix(void *m);
void SetTransMatrix(void *m);
void Gte_TransformVertices(void *a, void *b, void *c, s16 n);

void Nebula_DrawSphere(void)
{
  u32 *frameColor;
  NebulaHeap *updateHeap;
  PTag *ot;
  u32 *verts;
  s32 accRed;
  s32 acc;
  s32 r;
  s32 g;
  s32 b;
  u32 c;
  u32 *src;
  u16 *dB;
  u16 *dG;
  u16 *dR;
  u16 *accB;
  u16 *accG;
  u16 *accR;
  u32 *col32;
  u32 *q1;
  u32 *q0;
  u32 *p1;
  u32 *p0;
  u32 *rgb;
  u8 *flags;
  PolyG4 *cur;
  NebulaHeap *heap;
  s32 rs;
  s32 count;
  s16 idx;
  s32 v;
  s32 a0;
  s32 a1;
  s32 offB;
  s32 col1;
  s32 col;
  s32 row;
  s32 drow;
  s32 s3;
  s32 row3;
  s32 s2;
  u16 *accR3;
  u16 *accB3;
  s16 idx3;
  s32 start;
  s32 off;
  s32 x;
  NebulaHeap *h3;
  s32 limit;
  s32 mat[8];
  verts = D_80059AD8;
  limit = ((*((s16 *) (D_80058C98 + 0xAC))) * 0x4AB) >> 11;
  D_8005B414[0] = 0;
  D_8005B418 = 0;
  D_8005B41C = 0;
  MulMatrix0(D_8005B414 - 5, D_8005D900.mat, mat);
  SetRotMatrix(mat);
  SetTransMatrix(D_8005B414 - 5);
  count = ((((D_8005D900.rowEnd - (rs = D_8005D900.rowStart)) + 1) << 5) / 3) + 1;
  Gte_TransformVertices((D_8005D900.mat + 0x20) + (rs << 8), verts + ((s16) (rs << 5)), D_8005AB70 + ((s16) (rs << 5)), count);
  heap = D_8005D900.heap;
  start = D_8005D900.rowStart;
  cur = D_80056B18;
  flags = heap->flags;
  off = start << 5;
  flags += off;
  D_8005AB70[0] |= 0x1000;
  D_8005AB72 |= 0x1000;
  rgb = heap->colors;
  a1 = off;
  for (drow = start; drow < D_8005D900.rowEnd; drow++)
  {
    for (x = 0; x < 0x20; x++)
    {
      if ((limit < D_8005AB70[x + (drow << 5)]) && ((*flags) != 0))
      {
        a0 = x + a1;
        offB = ((x + 1) & 0x1F) + a1;
        p0 = verts + a0;
        p1 = verts + offB;
        cur->xy0 = p0[0];
        cur->xy1 = p1[0];
        cur->xy2 = p0[0x20];
        cur->xy3 = p1[0x20];
        p0 = rgb + a0;
        p1 = rgb + offB;
        cur->rgb0 = p0[0];
        cur->rgb1 = p1[0];
        cur->rgb2 = p0[0x20];
        *((u32 *) (((u8 *) cur) + 0x1C)) = p1[0x20];
        cur->len = 8;
        ((u8 *) cur)[7] = 0x38;
        ot = (PTag *) (D_80056B1C + 0x3068);
        cur->addr = ot->addr;
        ot->addr = (u32) cur;
        cur++;
      }
      flags++;
    }

    a1 += 0x20;
  }

  D_80056B18 = cur;
  col1 = ((((u32) (&D_8005FA84)) >> 31) >> 1) | ((u32) (&D_8005FA84));
  {
    NebulaGlobals *gl = (NebulaGlobals *) (col1 - 0x2184);
    if (gl->frozen == 0)
    {
      s2 = D_8005D900.rowStart;
      updateHeap = gl->heap;
      idx = s2 << 5;
      col32 = &updateHeap->colors[idx];
      accR = &updateHeap->accR[idx];
      accG = &updateHeap->accG[idx];
      accB = &updateHeap->accB[idx];
      dR = &updateHeap->deltaR[D_8005D900.heap->key][idx];
      dG = &updateHeap->deltaG[D_8005D900.heap->key][idx];
      dB = &updateHeap->deltaB[D_8005D900.heap->key][idx];
      row = s2;
      if (s2 < (gl->rowEnd + 1))
      {
        do
        {
          for (col = 0; col < 0x20; col++)
          {
            c = *col32;
            r = c & 0xFF;
            g = ((s32) (c & 0xFF00)) >> 8;
            b = (c >> 16) & 0xFF;
            accRed = (*accR) + (*(dR++));
            v = ((s16) accRed) >> 8;
            *accR = accRed;
            if (v != 0)
            {
              r += v;
              *accR = accRed & 0xFF;
            }
            acc = (*accG) + (*(dG++));
            v = 8;
            v = ((s16) acc) >> v;
            *accG = acc;
            if (v != 0)
            {
              g += v;
              *accG = acc & 0xFF;
            }
            acc = (*accB) + (*(dB++));
            v = ((s16) acc) >> 8;
            *accB = acc;
            if (v != 0)
            {
              b += v;
              *accB = acc & 0xFF;
            }
            *col32 = (r + (g << 8)) + (b << 16);
            col32++;
            accR++;
            accG++;
            accB++;
          }

        }
        while ((++row) < (D_8005D900.rowEnd + 1));
      }
      D_8005D900.heap->tick++;
      if (D_8005D900.heap->tick >= D_8005D900.heap->tickMax)
      {
        D_8005D900.heap->key++;
        if (D_8005D900.heap->key >= D_8005D900.heap->keyCount)
        {
          D_8005D900.heap->key = 0;
        }
        D_8005D900.heap->tick = 0;
        s3 = D_8005D900.rowStart;
        h3 = D_8005D900.heap;
        idx = s3 << 5;
        frameColor = &h3->colors[idx];
        accR3 = &h3->accR[idx];
        accB3 = &h3->accB[idx];
        src = &h3->frames[D_8005D900.heap->key][idx];
        for (row = s3; row < (D_8005D900.rowEnd + 1); row++)
        {
          for (col = 0; col < 0x20; col++)
          {
            *(frameColor++) = *(src++);
            *((u32 *) accR3) = 0;
            accR3 += 2;
            *(accB3++) = 0;
          }

        }

      }
    }
  }
}
