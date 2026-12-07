/** Ai_InitFaceTargetManeuver @ 0x80083F10 (GAME.OVL) [confirmed]
 * Prepares the maneuver struct param_3 (duration param_4, shift param_5, current forward/up axes
 * obj+0x110/0x116/0x11C, direction toward the target with random perturbation, relative roll from
 * Ai_GetRollToTarget). Callers: Ai_UpdateFaceTargetManeuver and Boss_Update 800FE778: used by the boss, not by
 * common ships.
 */
#include "common.h"

typedef struct FaceManeuver {
    u16 t;          /* 0x00 */
    u16 duration;   /* 0x02 */
    u8 shift;       /* 0x04 */
    s8 rollDir;     /* 0x05 */
    u16 spread;     /* 0x06 */
    s16 jitter[3];  /* 0x08 */
    s16 from[3];    /* 0x0E */
    s16 up[3];      /* 0x14 */
    s16 to[3];      /* 0x1A */
    u16 retries;    /* 0x20 */
    u8 delay;       /* 0x22 */
    u8 pad23;
    s16 roll;       /* 0x24 */
    s16 rotX;       /* 0x26 */
    s16 rollTarget; /* 0x28 */
    s16 rollRate;   /* 0x2A */
    s16 coast;      /* 0x2C */
    u8 noRoll;      /* 0x2E */
    u8 wait;        /* 0x2F */
    s16 lastRate;   /* 0x30 */
} FaceManeuver;

typedef struct AiShip {
    u8 pad00[0x12];
    s16 rollSpeed;  /* 0x12 */
    s32 pos[3];     /* 0x14 */
    u8 pad20[0x10C - 0x20];
    s16 m[3][3];    /* 0x10C */
} AiShip;

extern s32 g_RandomSeed;
void Vec3_Sub(s32 *out, void *a, void *b);
void Math_NormalizeVector(s32 *in, s32 *out);
void VectorNormal(s32 *in, s32 *out);
s32 Math_DotProduct(s32 *a, s32 *b);
s32 Ai_GetRollToTarget(AiShip *a, AiShip *b);

void Ai_InitFaceTargetManeuver(AiShip *ai, AiShip *tgt, FaceManeuver *m, s32 duration, s32 shift, s32 wait,
                               s32 spread, s32 retries, s32 roll)
{
    s32 v[4];
    s32 w[3];
    s32 r;

    m->t = 0;
    m->duration = duration;
    m->delay = 0;
    m->shift = shift;
    m->wait = wait;
    m->spread = spread;
    m->from[0] = ai->m[0][2];
    m->from[1] = ai->m[1][2];
    m->from[2] = ai->m[2][2];
    m->up[0] = -ai->m[0][1];
    m->up[1] = -ai->m[1][1];
    m->up[2] = -ai->m[2][1];
    m->jitter[0] = ((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & spread) - (spread >> 1);
    m->jitter[1] = ((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & spread) - (spread >> 1);
    m->jitter[2] = ((g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5)) & spread) - (spread >> 1);
    if (retries == 0) {
        m->rotX = 0;
    }
    m->retries = retries;
    Vec3_Sub(v, tgt->pos, ai->pos);
    Math_NormalizeVector(v, v);
    v[0] += m->jitter[0];
    v[1] += m->jitter[1];
    v[2] += m->jitter[2];
    VectorNormal(v, v);
    m->to[0] = v[0];
    m->to[1] = v[1];
    m->to[2] = v[2];
    r = Ai_GetRollToTarget(ai, tgt);
    m->roll = 0;
    m->rollTarget = r;
    m->rollRate = 0;
    m->lastRate = 0;
    m->coast = 0;
    m->rollDir = r >> m->shift;
    if (__builtin_abs(r) <= 100) {
        m->noRoll = 0;
        return;
    }
    if (roll != 0) {
        Vec3_Sub(v, tgt->pos, ai->pos);
        Math_NormalizeVector(v, v);
        w[0] = ai->m[0][2];
        w[1] = ai->m[1][2];
        w[2] = ai->m[2][2];
        if (Math_DotProduct(v, w) < 0xDAD) {
            roll = r = 0;
        }
    }
    m->noRoll = roll;
}
