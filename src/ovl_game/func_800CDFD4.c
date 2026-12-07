/** Borg_RaycastNearestHit @ 0x800CDFD4 (GAME.OVL) [confirmed]
 * Brings segment param_2-param_3 into the ship's system; for nearby nodes (BorgTube_CollectNearbyNodes level 3)
 * tries boxes with margin 2000, then Coll_SegmentVsBoxes, and returns in param_4 the nearest contact to
 * 80115ed4+0x14 (player); callers Ai_TryFireAtPlayer 80102b48 and BorgTube_UpdateSpinner 80102198.
 */
#include "common.h"

typedef struct { s32 x, y, z; } Vec3;
typedef struct Mesh {
    u8 pad0[0xC];
    struct Hull *hull;
} Mesh;
typedef struct Hull {
    u8 pad0[0x10];
    s32 faceCount;
    u8 *faces;
} Hull;
typedef struct Part {
    s16 extX, extY, extZ;
    u8 pad0[0x8 - 0x6];
    s32 x, y, z;
    u8 pad1[0x18 - 0x14];
    s16 rotX, rotY, rotZ;
    u8 pad2[0x2C - 0x1E];
    Mesh *mesh;
} Part;
typedef struct Model {
    u8 pad0[0x18];
    u8 *parts;
    u8 pad1[100 - 0x1C];
} Model;
typedef struct Body {
    u8 pad0[0xD];
    s8 shift;
    u8 pad1[0x14 - 0xE];
    s32 x, y, z;
    u8 pad2[0x10C - 0x20];
    u8 matrix[0x160 - 0x10C];
    s16 modelIndex;
} Body;
typedef struct Caster {
    Body *body;
} Caster;
typedef struct Nearby {
    u8 pad0[0x54];
    s32 nodes[20];
    s32 count;
    u8 pad1[0x678 - 0xA8];
} Nearby;
typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
} Ship;

extern Nearby *D_80117144;
extern Ship *D_80115ED4;
extern Model D_8005C9B0[];
extern u8 D_8005B3E0[];
extern u8 D_8011D7B8[];

extern void BorgTube_CollectNearbyNodes(Caster *c, s32 *nodes, s32 *count, s32 mode);
extern void ApplyTransposeMatrixLV(void *m, void *in, void *out);
extern void ApplyMatrixLV(void *m, void *in, void *out);
extern void Math_EulerToMatrix(void *m, s32 x, s32 y, s32 z);
extern s32 Math_ClipSegmentToBox(void *a, void *b, void *box);
extern s32 Coll_SegmentVsFaces(void *faces, void *b, void *a);
extern u32 Math_ApproxDistance3(s32 x, s32 y, s32 z);

s32 Borg_RaycastNearestHit(Caster *caster, Vec3 *start, Vec3 *end, Vec3 *out)
{
  Vec3 b;
  Vec3 a;
  Vec3 pb;
  Vec3 pa;
  Vec3 box;
  Vec3 hit;
  Model *model;
  Part *part;
  Mesh *mesh;
  u8 *face;
  u32 best;
  s32 i;
  s32 n;
  s32 j;
  u32 d;
  BorgTube_CollectNearbyNodes(caster, D_80117144->nodes, &D_80117144->count, 3);
  a.x = start->x - caster->body->x;
  a.y = start->y - caster->body->y;
  a.z = start->z - caster->body->z;
  b.x = end->x - caster->body->x;
  b.y = end->y - caster->body->y;
  b.z = end->z - caster->body->z;
  a.x >>= caster->body->shift;
  a.y >>= caster->body->shift;
  a.z >>= caster->body->shift;
  b.x >>= caster->body->shift;
  b.y >>= caster->body->shift;
  b.z >>= caster->body->shift;
  ApplyTransposeMatrixLV(caster->body->matrix, &a, &a);
  ApplyTransposeMatrixLV(caster->body->matrix, &b, &b);
  model = &D_8005C9B0[caster->body->modelIndex];
  best = 0x80000000;
  for (i = 0; i < D_80117144->count; i++)
  {
    n = D_80117144->nodes[i];
    part = (Part *) (model->parts + (n * 0x30));
    Math_EulerToMatrix(D_8005B3E0, part->rotX, part->rotY, part->rotZ);
    pa.x = a.x - part->x;
    pa.y = a.y - part->y;
    pa.z = a.z - part->z;
    pb.x = b.x - part->x;
    pb.y = b.y - part->y;
    pb.z = b.z - part->z;
    ApplyTransposeMatrixLV(D_8005B3E0, &pa, &pa);
    ApplyTransposeMatrixLV(D_8005B3E0, &pb, &pb);
    box.x = part->extX + 2000;
    box.y = part->extY + 2000;
    box.z = part->extZ + 2000;
    if (Math_ClipSegmentToBox(&pa, &pb, &box))
    {
      mesh = part->mesh;
      face = mesh->hull->faces;
      for (j = 0; j < mesh->hull->faceCount; j++)
      {
        if (Coll_SegmentVsFaces(face, &pb, &pa) == 1)
        {
          ApplyMatrixLV(D_8005B3E0, D_8011D7B8, &pb);
          pb.x += part->x;
          pb.y += part->y;
          pb.z += part->z;
          pb.x <<= caster->body->shift;
          pb.y <<= caster->body->shift;
          pb.z <<= caster->body->shift;
          ApplyMatrixLV(caster->body->matrix, &pb, &pb);
          pb.x += caster->body->x;
          pb.y += caster->body->y;
          pb.z += caster->body->z;
          n = Math_ApproxDistance3(D_80115ED4->x - pb.x, D_80115ED4->y - pb.y, D_80115ED4->z - pb.z);
          d = n;
          if (d < best)
          {
            hit.x = pb.x;
            hit.y = pb.y;
            hit.z = pb.z;
            best = d;
          }
        }
        face += 0x28;
      }

    }
  }

  if (best == 0x80000000)
  {
    return 0;
  }
  out->x = hit.x;
  out->y = hit.y;
  out->z = hit.z;
  return 1;
}
