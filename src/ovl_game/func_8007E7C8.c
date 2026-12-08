#include "common.h"
/** Ai_StartPathFlight @ 0x8007E7C8 (GAME.OVL) [confirmed]
 * Ai_InitPathFollow + writes start/end points in obj+0x54+0x40/+0x50, builds the spline
 * (Path_BuildSplineControls) and final matrix (Path_BuildNodeOrientation/MulMatrix0), then Ai_PlanPathBraking
 * and Ai_UpdatePathAimPoint. Callers: Ai_StartPathToRandomNode, Ai_StartRangePathLeg.
 */

typedef struct V4 { s32 x, y, z, w; } V4;
typedef struct PathData {
    u8 pad0[0x40];
    V4 start;
    V4 end;
    u8 pad60[0x90 - 0x60];
    s32 matrix[8];
} PathData;
typedef struct PathObj { u8 pad0[0x7C]; PathData *data; } PathObj;
typedef struct PathFollow { PathObj *obj; u8 pad4[0x54 - 4]; s32 state[1]; } PathFollow;
typedef struct Owner { u8 pad0[0x1C]; u8 *base; } Owner;

PathFollow *Ai_InitPathFollow(void *, s32, s32, s32, s32, s32);
void Vec3_Sub(s32 *, void *, void *);
void Vec3_SubInPlace(s32 *, void *);
void Ai_BuildTargetOrientation(s32 *, s32 *, s32);
void MulMatrix0(s32 *, void *, s32 *);
void Path_BuildSplineControls(void *, s32, void *, s32, s32 *);
void Path_EvalPoint(void *, s32 *, s32);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Math_ScaleVectorMulDiv(s32 *, s32, s32, s32, s32);
void Ai_PlanPathBraking(PathFollow *, void *);
void Ai_UpdatePathAimPoint(PathFollow *, void *);

void Ai_StartPathFlight(Owner *owner, s32 arg1, s32 arg2, V4 *from, V4 *to, u8 arg5, s32 *matrix, s32 arg7, s32 arg8) {
    s32 m1[8];
    s32 m2[8];
    s32 v1[4];
    s32 v2[4];
    u8 madeMatrix;
    PathFollow *f;
    u8 *flags;

    f = (PathFollow *)owner->base;
    madeMatrix = 0;
    flags = (u8 *)f + 0x54;
    f = Ai_InitPathFollow(owner, arg2, arg1, arg7, 1, arg5);
    if (f != 0) {
        f->obj->data->start = *from;
        f->obj->data->end = *to;
        if (matrix == 0) {
            matrix = m1;
            Vec3_Sub(v1, &f->obj->data->end, from);
            Ai_BuildTargetOrientation(v1, m2, arg2);
            madeMatrix = 1;
            MulMatrix0(m2, f->obj->data->matrix, matrix);
        }
        Path_BuildSplineControls(owner, arg1, f->obj->data, 0, matrix);
        if (arg2 != 0) {
            if (!(flags[0x10] & 0x10)) {
                Path_EvalPoint(f->obj->data, v1, 0x1F);
                Path_EvalPoint(f->obj->data, v2, 0x1E);
                Vec3_SubInPlace(v1, v2);
                Math_NormalizeVector(v1, v1);
                {
                    s32 dist = Math_ApproxDistance3(from->x - to->x, from->y - to->y, from->z - to->z);
                    Math_ScaleVectorMulDiv(v1, dist, arg8, dist, 1);
                }
                Vec3_SubInPlace(&f->obj->data->end, v1);
                if (madeMatrix != 0) {
                    Vec3_Sub(v1, &f->obj->data->end, from);
                    Ai_BuildTargetOrientation(v1, m2, arg2);
                    MulMatrix0(m2, f->obj->data->matrix, matrix);
                }
                Path_BuildSplineControls(owner, arg1, f->obj->data, 0, matrix);
            }
        }
        Ai_PlanPathBraking(f, f->state);
        Ai_UpdatePathAimPoint(f, f->state);
    }
}
