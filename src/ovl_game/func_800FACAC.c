#include "common.h"

typedef struct { short vx, vy, vz, pad; } SVec;
typedef struct { short v[4]; } __attribute__((aligned(2))) SV2;
typedef struct { int m[8]; } Mtx;
extern int Cam_ObjectViewMatrixNear(void *, void *, Mtx *);
extern void SetRotMatrix(Mtx *);
extern void SetTransMatrix(Mtx *);
extern int RotTransPers(SVec *, int *, int *, int *);
extern int rsin(int);
extern int rcos(int);
extern void Gfx_AddPrimByDepthLen(int, void *, int);
extern void Obj_Destroy(void *);
extern int g_RandomSeed;
extern char *D_80056B18;
extern char *g_CurrentCamera;
extern short D_80058DCC;
extern char D_8005BDC4[];
extern char D_8005BF84[];
extern int D_8011E0B0, D_8011E0B4, D_8011E0B8, D_8011E0BC;

typedef struct {
    char *owner;
    SVec pts[3];
    short count[5];
} Sub;
typedef struct {
    char pad[0x54];
    Sub s;
    char pad2[0xB8 - 0x7C];
    int life;
} Beam;

typedef struct { short x, y; } SXY;

void func_800FACAC(Beam *self)
{
  Sub *b = &self->s;
  char *owner = b->owner;
  int isCam = 0;
  void *ref;
  SVec *p;
  short *cnt;
  SVec v;
  Mtx m;
  SXY sxy;
  int dummy;
  int out;
  int pad2;
  int i;
  int shift;
  int depth;
  if ((*((char **) (g_CurrentCamera + 4))) == owner)
  {
    isCam = (*((short *) (g_CurrentCamera + 0x98))) == 0;
  }
  if ((*((int *) (owner + 0xFC))) & 0x20000)
  {
    ref = D_8005BDC4;
  }
  else
  {
    ref = owner + 0x10C;
    if ((*((int *) (owner + 0xFC))) & 0x40000)
    {
      ref = D_8005BF84;
    }
  }
  if ((self->life != 0) && ((*((signed char *) (owner + 0xC))) != 0))
  {
    if (!isCam)
    {
      p = b->pts;
      cnt = b->count;
      dummy = 0;
      shift = Cam_ObjectViewMatrixNear(owner + 0x14, ref, &m);
      if (shift >= 0)
      {
        SetRotMatrix(&m);
        SetTransMatrix(&m);
        for (i = 0; i < 5; ({ do { i++; } while (0); }), cnt++)
        {
          if (dummy)
          {
            v.vx = (p[0].vx + p[1].vx) >> 1;
            v.vy = (p[0].vy + p[1].vy) >> 1;
            v.vz = (p[0].vz + p[1].vz) >> 1;
            p++;
            dummy = 0;
          }
          else
          {
            *((SV2 *) (&v)) = *((SV2 *) p);
            dummy = 1;
          }
          if (self->life < 4)
          {
            if ((*cnt) == 0)
            {
              continue;
            }
            *cnt = (*cnt) - 1;
          }
          else
            if ((*cnt) < 4)
          {
            *cnt = (*cnt) + 1;
          }
          if ((*cnt) > 0)
          {
            depth = RotTransPers(&v, (int *) (&sxy), &out, &out) << (shift + 2);
            if (depth > 0)
            {
              int r;
              int a;
              int ang;
              int s;
              int sn;
              int cs;
              char *prim;
              r = 0x20000 / depth;
              a = ((-g_RandomSeed) >> 3) ^ (g_RandomSeed << 5);
              ang = (a & 0x7FFFFFFF) % 4095;
              s = (r * (*cnt)) >> 2;
              g_RandomSeed = a;
              sn = rsin(ang) * s;
              cs = rcos(ang) * s;
              prim = D_80056B18;
              *((short *) (prim + 0x8)) = sxy.x + (sn >> 12);
              *((short *) (prim + 0xA)) = sxy.y - (cs >> 13);
              *((short *) (prim + 0x10)) = sxy.x + (cs >> 12);
              *((short *) (prim + 0x12)) = sxy.y + (sn >> 13);
              *((short *) (prim + 0x18)) = sxy.x - (cs >> 12);
              *((short *) (prim + 0x1A)) = sxy.y - (sn >> 13);
              *((short *) (prim + 0x20)) = sxy.x - (sn >> 12);
              *((short *) (prim + 0x22)) = sxy.y + (cs >> 13);
              *((int *) (prim + 0x4)) = 0x2E805050;
              *((int *) (prim + 0xC)) = D_8011E0B0;
              *((int *) (prim + 0x14)) = D_8011E0B4;
              *((int *) (prim + 0x1C)) = D_8011E0B8;
              *((int *) (prim + 0x24)) = D_8011E0BC;
              Gfx_AddPrimByDepthLen(depth, prim, 0x09000000);
              D_80056B18 += 0x28;
            }
          }
        }

      }
    }
    if (D_80058DCC == 0)
    {
      do { i = (self->life = self->life - 1); } while (0);
    }
  }
  else
  {
    do { p = (SVec *) self; } while (0);
    Obj_Destroy((void *) p);
    *((int *) (owner + 0x104)) &= ~0x20;
  }
}
