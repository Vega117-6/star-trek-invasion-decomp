/** Obj_TransferPointBetweenParts @ 0x801033BC (GAME.OVL) [confirmed]
 * Takes the vector at param_3+0x10, moves it out of part param_3+0x24 with
 * ApplyTransposeMatrixLV(Obj_GetPartWorldMatrix) and into part param_2 with ApplyMatrixLV, then adds the world
 * origin of param_2 into param_3; no direct caller.
 */
#include "common.h"

void Obj_GetPartWorldMatrix(s32, s32, void *);
void ApplyTransposeMatrixLV(void *, void *, void *);
void ApplyMatrixLV(void *, void *, void *);
void Obj_GetPartOriginWorld(s32, s32, void *);
void Vec3_AddInPlace(void *, void *);
typedef struct V { s32 a,b,c,d; } V;
typedef struct P { s32 u[4]; V v; s32 w; s32 idx; } P;

void Obj_TransferPointBetweenParts(s32 unused, s32 partIndex, P *point, s32 *obj) {
    s32 matrix[8];
    V vec;
    vec = point->v;
    Obj_GetPartWorldMatrix(*obj, point->idx, matrix);
    ApplyTransposeMatrixLV(matrix, &vec, &vec);
    Obj_GetPartWorldMatrix(*obj, partIndex, matrix);
    ApplyMatrixLV(matrix, &vec, &vec);
    Obj_GetPartOriginWorld(*obj, partIndex, point);
    Vec3_AddInPlace(point, &vec);
}
