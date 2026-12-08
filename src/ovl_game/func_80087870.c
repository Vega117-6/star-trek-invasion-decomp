#include "common.h"
/** Fx_EmitWreckEdgeSparks @ 0x80087870 (GAME.OVL) [confirmed]
 * Verified: param_2 = break edge entry (count +0, vertices +4, base/direction vector SVECTOR at +0x14, stride
 * 0x1C of table 0x8005CA10[type*25]+0xC); point = random vertex brought closer to vector +0x14 by a factor
 * 1/Rand(1,10), brought to world with ApplyMatrix (matrix +0x10C) and byte scale +0xD; emits
 * Fx_SpawnSparkJet(n=1,speed 300,color -1 or -3 if model==7,fade 0x1E,spread 0x80), with probability 1/4
 * Fx_SpawnDebris (8010b8d4) and always a discharge Fx_DrawLightningBolt (80028030, param 8,0x1FF,0x0FFFFFF0)
 * between the point and another random vertex. All CPU/matrices
 */

typedef struct {
    u8 pad00[0x6E];
    s16 kind;
} ObjDef;

typedef struct {
    ObjDef *def;
    u8 pad04[0x09];
    s8 shift;
    u8 pad0E[0x06];
    s32 px, py, pz;
    u8 pad20[0xEC];
    u8 matrix[1];
} Obj;

typedef struct {
    s16 x, y, z, pad;
} EdgeVert;

typedef struct {
    s32 count;
    EdgeVert *verts;
    u8 pad08[0x0C];
    s16 cx, cy, cz;
} Edges;

extern s32 Math_RandRange(s32 lo, s32 hi);
extern void ApplyMatrix(void *m, void *in, void *out);
extern void VectorNormal(void *in, void *out);
extern void Fx_SpawnSparkJet(void *pos, void *dir, s32 a, s32 b, s32 c, s32 d, s32 e);
extern void Fx_SpawnDebris(void *pos, void *dir, s32 a, s32 b, s32 c, s32 d, s32 e, void *owner);
extern void Fx_DrawLightningBolt(void *a, void *b, s32 w, s32 h, s32 col, s32 e);

void Fx_EmitWreckEdgeSparks(Obj *obj, Edges *edges)
{
  s32 pos[3];
  s32 pos2[3];
  s32 dir[3];
  s16 local[3];
  EdgeVert *v;
  int new_var;
  void *p;
  v = &edges->verts[Math_RandRange(0, edges->count - 1)];
  local[0] = v->x - ((v->x - edges->cx) / Math_RandRange(1, 10));
  local[1] = v->y - ((v->y - edges->cy) / Math_RandRange(1, 10));
  new_var = 10;
  local[2] = v->z - ((v->z - edges->cz) / Math_RandRange(1, 10));
  ApplyMatrix(obj->matrix, local, pos);
  p = &edges->cx;
  if (obj->shift >= 0)
  {
    pos[0] <<= obj->shift;
    pos[1] <<= obj->shift;
    pos[2] <<= obj->shift;
  }
  else
  {
    pos[0] >>= -obj->shift;
    pos[1] >>= -obj->shift;
    pos[2] >>= -obj->shift;
  }
  pos[0] += obj->px;
  pos[1] += obj->py;
  pos[2] += obj->pz;
  ApplyMatrix(obj->matrix, p, dir);
 do { p = dir; } while (0);
  VectorNormal(p, p);
  if (obj->def->kind == 7)
  {
    Fx_SpawnSparkJet(pos, p, 1, 300, -3, 0x1E, 0x80);
  }
  else
  {
    Fx_SpawnSparkJet(pos, p, 1, 300, -1, 0x1E, 0x80);
  }
  if (Math_RandRange(0, 3) == 0)
  {
    dir[0] *= Math_RandRange(10, 20);
    dir[1] *= Math_RandRange(new_var, 20);
    dir[2] *= Math_RandRange(10, 20);
    Fx_SpawnDebris(pos, dir, Math_RandRange(0, 1) == 0, Math_RandRange(0, 1) == 0, 0, 0, -3, obj);
  }
  ApplyMatrix(obj->matrix, &edges->verts[Math_RandRange(0, edges->count - 1)], pos2);
  if (obj->shift >= 0)
  {
    pos2[0] <<= obj->shift;
    pos2[1] <<= obj->shift;
    pos2[2] <<= obj->shift;
  }
  else
  {
    pos2[0] >>= -obj->shift;
    pos2[1] >>= -obj->shift;
    pos2[2] >>= -obj->shift;
  }
  pos2[0] += obj->px;
  pos2[1] += obj->py;
  pos2[2] += obj->pz;
  Fx_DrawLightningBolt(pos, pos2, 8, 0x1FF, 0xFFFFFF0, 0);
}
