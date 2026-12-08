#include "common.h"
/** Ai_PlanPathBraking @ 0x80080290 (GAME.OVL) [confirmed]
 * Scans path samples from obj+0x54+0x12 to 0x1D: if the dot product of two consecutive segments is < 0xEE3
 * (tight curve) sets path+5 and reduces speed in proportion to the angle (minimum half of obj+0x54+0xC) and
 * calls Ai_ComputeBrakeIndex. Callers Ai_FollowPath, Ai_StartPathFlight, Ai_OrderFollowPath.
 */

int abs(int);
typedef struct PathData { u8 pad[0x7C]; s32 path; } PathData;
typedef struct Ctx { PathData *data; } Ctx;
typedef struct Plan { u8 pad0[5]; u8 brake; u8 brake2; u8 pad7[5]; s32 speed; u8 pad10[2]; u8 index; } Plan;

void Ai_GetPathPoint(s32, s32 *, s32, Plan *);
void Ai_ComputeBrakeIndex(Ctx *, Plan *, s32, s32, s32, s32);
s32 Math_DotProduct(s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void Vec3_SubInPlace(s32 *, s32 *);

void Ai_PlanPathBraking(Ctx *ctx, Plan *plan) {
    s32 p0[3];
    s32 p1[3];
    s32 p2[3];
    s16 i;
    s32 j;
    s16 start;
    s32 dot;
    s32 adot;
    s32 speed;
    s32 minSpeed;
    s32 target;

    i = plan->index;
    start = i;
    plan->brake = 0xFF;
    plan->brake2 = 0xFF;
    if (i < 30) {
        do {
            j = i;
            Ai_GetPathPoint(ctx->data->path, p0, j, plan);
            Ai_GetPathPoint(ctx->data->path, p1, j + 1, plan);
            Ai_GetPathPoint(ctx->data->path, p2, j + 2, plan);
            Vec3_SubInPlace(p2, p1);
            Vec3_SubInPlace(p1, p0);
            Math_NormalizeVector(p2, p2);
            Math_NormalizeVector(p1, p1);
            dot = Math_DotProduct(p2, p1);
            adot = abs(dot);
            if (adot < 0xEE3) {
                plan->brake = i + 1;
                target = plan->speed * (100 - (((0x1000 - adot) * 360) >> 12)) / 100;
                minSpeed = plan->speed / 2;
                if (target < minSpeed) {
                    target = minSpeed;
                }
                Ai_ComputeBrakeIndex(ctx, plan, plan->speed, target, j, start);
                return;
            }
            i++;
        } while ((s16)i < 30);
    }
}
