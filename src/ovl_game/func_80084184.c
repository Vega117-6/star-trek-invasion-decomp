/** Ai_UpdateFaceTargetManeuver @ 0x80084184 (GAME.OVL) [confirmed]
 * Interpolates the forward axis toward the stored direction (Math_LookAtMatrix on obj+0x10C), handles roll
 * obj+0x12, reinitializes with Ai_InitFaceTargetManeuver and returns true if dot(forward, toward target) > 2999.
 * Sole caller Boss_Update (boss, not common AI).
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

extern s32 g_FrameCounter;

void Math_LookAtMatrix(s32 *a, s32 *b, void *out);
void Math_RotateMatrixX(void *src, void *dst, s32 angle);
void Ai_InitFaceTargetManeuver(AiShip *ai, AiShip *tgt, FaceManeuver *m, s32 duration, s32 shift, s32 wait,
                               s32 spread, s32 retries, s32 roll);
void Vec3_Sub(s32 *out, void *a, void *b);
void Math_NormalizeVector(s32 *in, s32 *out);
s32 Math_DotProduct(s32 *a, s32 *b);

s32 Ai_UpdateFaceTargetManeuver(AiShip *ai, AiShip *tgt, FaceManeuver *m) {
    s32 mat[8];
    s32 va[3];
    s32 dir[3];
    s32 vb[3];
    s32 t0, t1, t2;
    s32 base;
    s16 cur;
    s32 lim;
    s32 diff;
    s32 *p;
    s32 x;
    s32 r;

    if (m->rotX != 0) {
        va[0] = m->from[0];
        va[1] = m->from[1];
        va[2] = m->from[2];
        vb[0] = m->up[0];
        vb[1] = m->up[1];
        vb[2] = m->up[2];
        Math_LookAtMatrix(va, vb, mat);
        Math_RotateMatrixX(mat, ai->m, m->rotX);
        return 0;
    }
    t0 = m->to[0];
    va[0] = t0;
    t1 = m->to[1];
    va[1] = t1;
    t2 = m->to[2];
    va[2] = t2;
    if (m->delay == 0) {
        if (m->t < m->duration) {
            if (m->noRoll == 0) {
                va[0] = m->from[0] + (((t0 - m->from[0]) * m->t) >> m->shift);
                va[1] = m->from[1] + (((t1 - m->from[1]) * m->t) >> m->shift);
                va[2] = m->from[2] + (((t2 - m->from[2]) * m->t) >> m->shift);
            }
            m->t++;
        } else {
            m->delay = m->wait + 1;
        }
    }
    if (m->delay != 0) {
        if (--m->delay == 0) {
            Ai_InitFaceTargetManeuver(ai, tgt, m, m->duration, m->shift, m->wait, m->spread, m->retries + 1,
                                      m->noRoll == 0);
        }
        va[0] = ai->m[0][2];
        va[1] = ai->m[1][2];
        va[2] = ai->m[2][2];
        p = dir;
        Vec3_Sub(p, tgt->pos, ai->pos);
        Math_NormalizeVector(p, p);
        return Math_DotProduct(va, p) >= 3000;
    }
    if (m->noRoll != 0) {
        diff = ((m->rollTarget * m->t) >> m->shift) - m->roll;
        lim = m->duration - __builtin_abs(m->lastRate * 2);
        if (m->t >= lim) {
            if (__builtin_abs(m->rollRate) > 0) {
                if (g_FrameCounter & 1) {
                    if (m->rollDir >= 0) {
                        m->rollRate--;
                    } else {
                        m->rollRate++;
                    }
                }
                ai->rollSpeed = m->rollRate;
            }
        } else {
            if (__builtin_abs(m->rollRate) < __builtin_abs(diff)) {
                if (g_FrameCounter & 1) {
                    if (m->rollDir >= 0) {
                        m->rollRate++;
                    } else {
                        m->rollRate--;
                    }
                }
                m->lastRate = ai->rollSpeed = m->rollRate;
                m->coast = __builtin_abs(diff) - __builtin_abs(ai->rollSpeed);
            } else {
                ai->rollSpeed = diff;
                {
                    s16 c = m->coast;
                    if (c != 0) {
                        s16 rs;
                        m->coast = c - 1;
                        rs = ai->rollSpeed;
                        ai->rollSpeed = (rs >= 0) ? rs + 1 : rs - 1;
                    }
                }
            }
        }
        m->roll += ai->rollSpeed;
    } else {
        vb[0] = -ai->m[0][1];
        vb[1] = -ai->m[1][1];
        vb[2] = -ai->m[2][1];
        Math_LookAtMatrix(va, vb, ai->m);
    }
    return 0;
}
