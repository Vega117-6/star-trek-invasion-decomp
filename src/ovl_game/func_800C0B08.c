#include "common.h"

s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_ScaleMatrixRot(void *src, void *dst, s32 scale);
void Math_CopyMatrixRot(void *src, void *dst);
void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
void Fx_DrawWorldSprite(s32 *pos, s32 id, s32 color, s32 flag);
void Model_DrawAt(s32 model, void *pos, void *mat, s32 flags, s32 a, s32 b, s32 c);
s32 Snd_Play(s32 id, s32 vol);
void Snd_Stop(s32 h);
void Voice_Queue(s32 id);
s32 rand(void);

extern s32 D_80056964;
extern s32 D_80056994;
extern s32 g_FrameCounter;
extern s32 D_80056AF4;
extern u8 *g_CurrentCamera;
extern s16 D_80058DCC;
extern s32 D_80058E1A;
extern u8 D_8005BDA8[];
extern u8 *g_ShipTypes;
extern s16 D_8011DAF6;

#define G20E (*(s32 *)((s8 *)&D_80058E1A + 0x20E))
#define G21E (*(s32 *)((s8 *)&D_80058E1A + 0x21E))

typedef struct {
    s16 base;
    u16 r2, r4, r6;
    s32 vx, vy, vz;
    s32 speed;
    s32 decel;
    s32 timer;
    s32 snd;
    s16 type;
} WSub;

typedef struct {
    u8 pad0[0xD];
    s8 flags;
    u16 rx, ry, rz;
    s32 x, y, z;
    u8 pad20[0x2C];
    void (*update)(void *);
    u8 pad50[4];
    WSub sub;
    u8 pad7c[0xB8 - 0x7C];
    s32 life;
    u8 padbc[0xFC - 0xBC];
    s32 state;
    u8 pad100[0xC];
    u8 mat[0x54];
    s16 model;
} Wreck;

void func_800C0B08(Wreck *obj)
{
  u8 *cam;
  WSub *sub;
  u8 *cs;
  u8 *st;
  s32 dist;
  s32 v;
  s32 r;
  s32 g;
  s32 b;
  s32 c0;
  s32 c1;
  s32 col;
  s32 pos[4];
  u8 mat[32];
  cam = (u8 *) (*((s32 *) (((u8 *) g_CurrentCamera) + 4)));
  sub = &obj->sub;
  if (D_80058DCC == 0)
  {
    if ((--obj->life) <= 0)
    {
      if (obj->sub.snd != 0)
      {
        Snd_Stop(obj->sub.snd);
        obj->sub.snd = 0;
      }
      goto done;
    }
    if (obj->sub.speed != 0)
    {
      obj->x += (obj->sub.vx * (obj->sub.speed >> 8)) >> 12;
      obj->y += (obj->sub.vy * (obj->sub.speed >> 8)) >> 12;
      obj->z += (obj->sub.vz * (obj->sub.speed >> 8)) >> 12;
      obj->sub.speed -= obj->sub.decel;
      if (obj->sub.speed <= 0)
      {
        obj->sub.speed = 0;
      }
    }
    if ((++sub->timer) == 30)
    {
      obj->state |= 0x10000;
    }
  }
  dist = Math_ApproxDistance3(obj->x - (*((s32 *) (((u8 *) cam) + 0x14))), obj->y - (*((s32 *) (((u8 *) cam) + 0x18))), obj->z - (*((s32 *) (((u8 *) cam) + 0x1C))));
  if (dist < 0xAF0)
  {
    cs = D_8005BDA8 + (D_80058DCC * 0x1C0);
    if (sub->type == 1)
    {
      if (D_8011DAF6 != 0)
      {
        *((s32 *) (((u8 *) cs) + 0x124)) += G20E * 4;
        if ((*((s32 *) (((u8 *) cs) + 0x124))) > 0xFEFF)
        {
          *((s32 *) (((u8 *) cs) + 0x124)) = 0xFF00;
        }
      }
      else
      {
        *((s32 *) (((u8 *) cs) + 0x120)) += G20E;
        if ((*((s32 *) (((u8 *) cs) + 0x120))) > 0xFF00)
        {
          *((s32 *) (((u8 *) cs) + 0x120)) = 0xFF00;
        }
      }
      r = 0x80;
      g = 0x20;
      b = 0x20;
    }
    else
    {
      st = g_ShipTypes + ((*((s16 *) (((u8 *) (*((u8 **) cam))) + 0xC8))) * 0x44);
      *((s32 *) (((u8 *) cam) + 0x38)) += ((*((s16 *) (((u8 *) st) + 0xC))) * 35) / 100;
      if ((*((s32 *) (((u8 *) cam) + 0x38))) > (*((s16 *) (((u8 *) st) + 0xC))))
      {
        *((s32 *) (((u8 *) cam) + 0x38)) = *((s16 *) (((u8 *) st) + 0xC));
      }
      r = 0x20;
      g = 0x20;
      b = 0x80;
    }
    Fx_AddScreenFlash(r, g, b);
    if (sub->snd != 0)
    {
      Snd_Stop(sub->snd);
      sub->snd = 0;
    }
    Snd_Play(0x36, 0xF);
    if ((g_FrameCounter - G21E) > 0xF0)
    {
      Voice_Queue((sub->type == 1) ? (0x386) : (0x107A));
      G21E = g_FrameCounter;
    }
    done:
    obj->update(obj);

    return;
  }
  {
    D_80056994 = sub->base + Math_RandRange(-60, 60);
    D_80056AF4 = g_FrameCounter << 7;
    if (dist < 0x9C40)
    {
      c0 = rand() & 0x3F;
      c1 = rand() & 0x3F;
      v = (rand() & 0x3F) + 0x30;
      col = c0 + (c1 << 8) + (v << 16);
      pos[0] = obj->x;
      pos[1] = obj->y;
      pos[2] = obj->z;

      Fx_DrawWorldSprite(pos, 0xB4, 0xFF5050, 1);
      Fx_DrawWorldSprite(pos, 0x226, col, 1);
    }
  }
  obj->rx = sub->r2;
  obj->ry = sub->r4;
  obj->rz = sub->r6;
  if (sub->timer < 16)
  {
    Math_ScaleMatrixRot(obj->mat, mat, sub->timer * 16);
  }
  else
    if (obj->life >= 64)
  {
    Math_CopyMatrixRot(obj->mat, mat);
  }
  else
  {
    Math_ScaleMatrixRot(obj->mat, mat, obj->life * 4);
  }
  if (sub->type == 1)
  {
    D_80056964 = 0x3030FF;
  }
  else
  {
    D_80056964 = 0xFF3030;
  }
  Model_DrawAt(obj->model, &obj->x, mat, obj->flags, 0, 1, 0);
  D_80056964 = 0;
  D_80056994 = 0;
  D_80056AF4 = 0;
}
