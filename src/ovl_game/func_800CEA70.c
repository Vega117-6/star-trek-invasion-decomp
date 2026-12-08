#include "common.h"
/** BorgTube_CollideSegmentWithNode @ 0x800CEA70 (GAME.OVL) [confirmed]
 * Brings the segment into the node's system (scale shift, ApplyTransposeMatrixLV, node offset +8/+0xc/+0x10),
 * box test, then Coll_SegmentVsBoxes on the collision record (node+0x2c)+0xc; if it hits, calls
 * Borg_ComputeContactPoint and returns 1; sole caller Borg_CollidePlayerShip.
 */

typedef struct CollMesh {
    s16 c[3];
    s16 pad0;
    s16 e[3];
    s16 pad1;
    s32 count;
    struct CollMesh *children;
    s32 pad2[4];
} CollMesh;

typedef struct Obj {
    u8 pad0[0xD];
    s8 shift;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0xEC];
    s32 mat[8];
} Obj;

typedef struct Node {
    u8 pad0[8];
    s32 org[3];
    u8 pad1[0x18];
    CollMesh *model;
} Node;

extern void *D_80117144;

void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
s32 Coll_SegmentVsFaces(CollMesh *m, s32 *a, s32 *b);
void Borg_ComputeContactPoint(Obj *o, s32 *p);

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define OUT(v, m, i) (ABS((v)[i] - (m)->c[i]) > (m)->e[i])
#define INSIDE(v, m) (IN(v, m, 0) && IN(v, m, 1) && IN(v, m, 2))

s32 BorgTube_CollideSegmentWithNode(Obj *obj, Node *node, s32 *p0, s32 *p1, s32 *off) {
    s32 a[3];
    s32 b[3];
    CollMesh *mesh;
    s32 n;
    s32 i;
    s32 *org;


    do { off = off; } while (0);
    { s32 p = p0[0]; s32 o = obj->pos[0];
      mesh = node->model;
      a[0] = p - o; }
    a[1] = p0[1] - obj->pos[1];
    a[2] = p0[2] - obj->pos[2];
    b[0] = p1[0] - obj->pos[0];
    b[1] = p1[1] - obj->pos[1];
    b[2] = p1[2] - obj->pos[2];
    a[0] = a[0] >> obj->shift;
    a[1] = a[1] >> obj->shift;
    a[2] = a[2] >> obj->shift;
    b[0] = b[0] >> obj->shift;
    b[1] = b[1] >> obj->shift;
    b[2] = b[2] >> obj->shift;
    a[0] -= off[0];
    a[1] -= off[1];
    a[2] -= off[2];
    b[0] -= off[0];
    b[1] -= off[1];
    b[2] -= off[2];
    ApplyTransposeMatrixLV(&obj->mat[0], a, a);
    ApplyTransposeMatrixLV(&obj->mat[0], b, b);
    a[0] -= node->org[0];
    a[1] -= node->org[1];
    a[2] -= node->org[2];
    b[0] -= node->org[0];
    b[1] -= node->org[1];
    b[2] -= node->org[2];
    ApplyTransposeMatrixLV((u8 *)D_80117144 + 0x59C, a, a);
    ApplyTransposeMatrixLV((u8 *)D_80117144 + 0x59C, b, b);
    org = node->org;
    mesh = *(CollMesh **)((u8 *)mesh + 0xC);
    { s32 c = mesh->c[0]; s32 h = mesh->e[0]; s32 p = a[0]; s32 d = p - c;
      if (d >= 0) { if (!(h < d)) goto next_a0; goto tryb; }
      else if (h < c - p) goto tryb;
      next_a0:; }
    { s32 c = mesh->c[1]; s32 p = a[1]; s32 h = mesh->e[1]; s32 d = p - c;
      if (d >= 0) { if (!(h < d)) goto next_a1; goto tryb; }
      else if (h < c - p) goto tryb;
      next_a1:; }
    if (!OUT(a, mesh, 2)) goto hit;
tryb:
    { s32 c = mesh->c[0]; s32 p = b[0]; s32 h = mesh->e[0]; s32 d = p - c;
      if (d >= 0) { if (!(h < d)) goto next_b0; return 0; }
      else if (h < c - p) return 0;
      next_b0:; }
    { s32 c = mesh->c[1]; s32 p = b[1]; s32 h = mesh->e[1]; s32 d = p - c;
      if (d >= 0) { if (!(h < d)) goto next_b1; return 0; }
      else if (h < c - p) return 0;
      next_b1:; }
    { s32 h = mesh->e[2]; s32 c = mesh->c[2]; s32 p = b[2]; s32 d = p - c;
      if (d >= 0) { if (!(h < d)) goto next_b2; return 0; }
      else if (h < c - p) return 0;
      next_b2:; }
hit:
    n = mesh->count;
    if (n == 0) {
        if (Coll_SegmentVsFaces(mesh, a, b) != 1) {
            return 0;
        }
        Borg_ComputeContactPoint(obj, org);
        return 1;
    }
    mesh = mesh->children;
    for (i = 0; i < n; mesh++, i++) {
        { s32 c = mesh->c[0]; s32 h = mesh->e[0]; s32 p = a[0]; s32 d = p - c;
          if (d >= 0) { if (!(h < d)) goto next2_a0; goto tryb2; }
          else if (h < c - p) goto tryb2;
          next2_a0:; }
        { s32 c = mesh->c[1]; s32 p = a[1]; s32 h = mesh->e[1]; s32 d = p - c;
          if (d >= 0) { if (!(h < d)) goto next2_a1; goto tryb2; }
          else if (h < c - p) goto tryb2;
          next2_a1:; }
        { s32 c = mesh->c[2]; s32 p = a[2]; s32 h = mesh->e[2]; s32 d = p - c;
          if (!(d >= 0 ? h < d : h < c - p)) goto hit2; }
    tryb2:
        { s32 c = mesh->c[0]; s32 p = b[0]; s32 h = mesh->e[0]; s32 d = p - c;
          if (d >= 0) { if (!(h < d)) goto next2_b0; continue; }
          else if (h < c - p) continue;
          next2_b0:; }
        { s32 c = mesh->c[1]; s32 p = b[1]; s32 h = mesh->e[1]; s32 d = p - c;
          if (d >= 0) { if (!(h < d)) goto next2_b1; continue; }
          else if (h < c - p) continue;
          next2_b1:; }
        { s32 h = mesh->e[2]; s32 c = mesh->c[2]; s32 p = b[2]; s32 d = p - c;
          if (d >= 0) { if (!(h < d)) goto next2_b2; continue; }
          else if (h < c - p) continue;
          next2_b2:; }
    hit2:
        if (Coll_SegmentVsFaces(mesh, a, b) == 1) {
            Borg_ComputeContactPoint(obj, org);
            return 1;
        }
    }
    return 0;
}
