#include "common.h"
/** Model_GetVertexWorld @ 0x8001CF7C (SLUS_009.24) [confirmed]
 * vertex param_4 (stride 8 bytes, short x,y,z) of the list *param_2 + offset param_3, ApplyMatrixLV(param_1),
 * then shift by param_6 (left if >0, right otherwise); callers BorgTube_UpdateDisabledSpinner and
 * Fx_UpdateShipArcs.
 */

typedef struct { s16 vx, vy, vz, pad; } SVec;
typedef struct { s32 vx, vy, vz, pad; } Vec;
typedef struct { SVec *verts; } Mesh;
void ApplyMatrixLV(void *m, Vec *in, Vec *out);

int abs(int);
void Model_GetVertexWorld(void *m, Mesh *mesh, Vec *pos, s32 idx, Vec *out, s32 shift) {
    out->vx = mesh->verts[idx].vx + pos->vx;
    out->vy = mesh->verts[idx].vy + pos->vy;
    out->vz = mesh->verts[idx].vz + pos->vz;
    ApplyMatrixLV(m, out, out);
    if (shift > 0) {
        out->vx = out->vx << shift;
        out->vy = out->vy << shift;
        out->vz = out->vz << shift;
    } else {
        out->vx = out->vx >> abs(shift);
        out->vy = out->vy >> abs(shift);
        out->vz = out->vz >> abs(shift);
    }
}
