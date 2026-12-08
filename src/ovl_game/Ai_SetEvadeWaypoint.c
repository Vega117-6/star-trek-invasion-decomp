#include "common.h"
/** Ai_SetEvadeWaypoint @ 0x800BFE10 (GAME.OVL) [confirmed]
 * Ai_StartAvoidance(.,0,0), direction = normalized param_2 with random jitter param_4 (and in turret mode
 * 8011E164 != 0 relative to the player's orientation), point = position + Z*param_3 written to ext+0x128..0x130
 * and state ext+0x80 = 0xF. Callers Ai_StartEvade and Ai_UpdateCombat.
 */

extern s16 D_8011E164;
extern u8 *D_80115ED4;
extern s32 D_8005695C;
void Ai_StartAvoidance(void *, s32, s32);
void Math_NormalizeVector(void *, s32 *);
void VectorNormal(s32 *, s32 *);
void Math_LookAtMatrix(s32 *, s32 *, s32 *);
void Math_AddScaledZAxis(s32 *, s32 *, s32);

#define RND() (D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5))
typedef struct { s32 v[4]; } Vec4;
typedef struct { u8 pad[0x18]; s32 y; u8 pad2[0xF2]; s16 m0; u8 p3[4]; s16 m1; u8 p4[4]; s16 m2; } PlY;
void Ai_SetEvadeWaypoint(u8 *ship, void *dir, s32 scale, s32 spread) {
    s32 mat[8];
    s32 up[3];
    s32 pos[4];
    s32 *p;
    s32 a;
    s32 r;
    s32 t;
    s32 mask;
    s32 half;
    u8 *pl;
    u8 *pl2;

    Ai_StartAvoidance(ship, 0, 0);
    Math_NormalizeVector(dir, pos);
    if (D_8011E164 == 0) {
        up[0] = -*(s16 *)(ship + 0x10E);
        up[1] = -*(s16 *)(ship + 0x114);
        up[2] = -*(s16 *)(ship + 0x11A);
    } else {
        p = pos;
        pl = D_80115ED4;
        up[0] = -((PlY *)pl)->m0;
        a = -((PlY *)pl)->m1;
        r = RND();
        up[1] = a;
        up[2] = -((PlY *)pl)->m2;
        r = 0xE0C - (r & 0x7FF);
        p[1] = r - __builtin_abs(a);
        VectorNormal(p, p);
    }
    if (spread != 0) {
        mask = spread & 0x7FFFFFFF;
        half = spread >> 1;
        pos[0] += (RND() & mask) - half;
        pos[1] += (RND() & mask) - half;
        pos[2] += (RND() & mask) - half;
    }
    Math_LookAtMatrix(pos, up, mat);
    *(Vec4 *)pos = *(Vec4 *)(ship + 0x14);
    Math_AddScaledZAxis(mat, pos, scale);
    if (D_8011E164 != 0) {
        pl2 = D_80115ED4;
        if (((PlY *)pl2)->y - pos[1] < 0x1388) {
            t = (RND() & 0xFFF) + 0x1388;
            pos[1] = ((PlY *)pl2)->y - t;
        }
    }
    *(s32 *)(*(u8 **)ship + 0x128) = pos[0];
    *(s32 *)(*(u8 **)ship + 0x12C) = pos[1];
    *(s32 *)(*(u8 **)ship + 0x130) = pos[2];
    *(s16 *)(*(u8 **)ship + 0x80) = 0xF;
}
