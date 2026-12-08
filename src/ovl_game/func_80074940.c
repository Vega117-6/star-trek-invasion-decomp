#include "common.h"
/** Proj_Bounce @ 0x80074940 (GAME.OVL) [confirmed]
 * Normal param_4 (or, if null, (projectile pos - obj+0x14 pos) >>5 normalized with Math_Sqrt); v +=
 * n*2*|v.n|>>12 on +0x44..4c, copies pos to prev +0x38, advances pos by one velocity, recomputes orientation
 * +0x18, flag +8|=0x800, for class 8 updates the short tail +0x74..78 = Z column * descriptor[0]>>12; callers
 * Collision_ProjectilesVsShip and ...ShipPart.
 */

typedef struct ProjObj {
    u8 pad0[2];
    u8 kind;
    u8 pad3[5];
    u16 flags;
    u8 padA[0x12];
    s16 m1C;
    u8 pad1E[4];
    s16 m22;
    u8 pad24[4];
    s16 m28;
    u8 pad2A[2];
    s32 pos[3];
    s32 prevPos[3];
    s32 vel[3];
    u8 pad50[0x1C];
    s32 *scale;
    u8 pad70[4];
    s16 out[3];
} ProjObj;

typedef struct Other {
    u8 pad[0x14];
    s32 pos[3];
} Other;

extern s32 Math_Sqrt(s32 v);
extern void Math_MatrixFromDirection(void *m, void *dir);

void Proj_Bounce(ProjObj *p, s32 unused, Other *o, s32 *n) {
    s32 v[3];
    s32 dx, dy, dz, len, dot, k, t0, t1;

    if (n == 0) {
        dx = (p->pos[0] - o->pos[0]) >> 5;
        v[0] = dx;
        dy = (p->pos[1] - o->pos[1]) >> 5;
        v[1] = dy;
        dz = (p->pos[2] - o->pos[2]) >> 5;
        v[2] = dz;
        len = Math_Sqrt(dx * dx + dy * dy + dz * dz) | 1;
        n = v;
        v[0] = (v[0] << 12) / len;
        v[1] = (v[1] << 12) / len;
        v[2] = (v[2] << 12) / len;
    }
    t0 = n[0];
    t1 = p->vel[0];
    dot = t0 * t1 + n[1] * p->vel[1] + n[2] * p->vel[2];
    k = (__builtin_abs(dot) >> 12) * 2;
    p->vel[0] = ((t0 * k) >> 12) + t1;
    p->vel[1] = ((n[1] * k) >> 12) + p->vel[1];
    p->vel[2] = ((n[2] * k) >> 12) + p->vel[2];
    p->prevPos[0] = p->pos[0];
    p->prevPos[1] = p->pos[1];
    p->prevPos[2] = p->pos[2];
    p->pos[0] = p->pos[0] + p->vel[0];
    p->pos[1] = p->pos[1] + p->vel[1];
    p->pos[2] = p->pos[2] + p->vel[2];
    Math_MatrixFromDirection((u8 *)p + 0x18, p->vel);
    p->flags |= 0x800;
    if (p->kind == 8) {
        s32 *s = p->scale;
        p->out[0] = (p->m1C * *s) >> 12;
        p->out[1] = (p->m22 * *s) >> 12;
        p->out[2] = (p->m28 * *s) >> 12;
    }
}
