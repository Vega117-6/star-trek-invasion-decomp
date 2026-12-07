/** Hazard_UpdateGravityWell @ 0x800CA654 (GAME.OVL) [confirmed]
 * Scans the global projectile list 8011A1E4 (next +0x68): within 0x10000 moves position +0x2C toward the well by
 * (0x10000-d)*0x4B0>>16 per direction>>12, within 0x4B0 calls Proj_Kill, and for class 8 (+2) realigns speed
 * +0x44 along pos minus previous pos +0x38 keeping the magnitude; does not touch ships.
 */
#include "common.h"

typedef struct Proj {
    u8 active;
    u8 pad1;
    u8 kind;
    u8 pad3[0x29];
    s32 pos[3];
    s32 target[3];
    s32 vel[3];
    u8 pad50[0x18];
    struct Proj *next;
} Proj;

typedef struct Well {
    u8 pad[0x14];
    s32 pos[3];
} Well;

extern Proj *D_8011A1E4;
extern s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
extern void Proj_Kill(Proj *p);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern s32 Math_Sqrt(s32 v);

void Hazard_UpdateGravityWell(Well *well) {
    Proj *p;
    s32 d[3];
    s32 dist;
    s32 limit;
    s32 force;
    s32 speed;

    p = D_8011A1E4;
    if (p == 0) {
        return;
    }
    limit = 0xFFFF;
    for (; p != 0; p = p->next) {
        if (p->active == 0) {
            continue;
        }
        d[0] = well->pos[0] - p->pos[0];
        d[1] = well->pos[1] - p->pos[1];
        d[2] = well->pos[2] - p->pos[2];
        if (d[0] > limit || d[1] > limit || d[2] > limit) {
            continue;
        }
        dist = Math_ApproxDistance3(d[0], d[1], d[2]);
        if (dist < 0x4B0) {
            Proj_Kill(p);
            continue;
        }
        if (dist > limit) {
            continue;
        }
        Math_NormalizeVector(d, d);
        dist = 0x10000 - dist;
        dist = (dist * 1200) >> 16;
        p->pos[0] += (d[0] * dist) >> 12;
        p->pos[1] += (d[1] * dist) >> 12;
        p->pos[2] += (d[2] * dist) >> 12;
        if (p->kind == 8) {
            speed = Math_Sqrt(p->vel[0] * p->vel[0] + p->vel[1] * p->vel[1] + p->vel[2] * p->vel[2]);
            d[0] = p->pos[0] - p->target[0];
            d[1] = p->pos[1] - p->target[1];
            d[2] = p->pos[2] - p->target[2];
            Math_NormalizeVector(d, d);
            p->vel[0] = (d[0] * speed) >> 12;
            p->vel[1] = (d[1] * speed) >> 12;
            p->vel[2] = (d[2] * speed) >> 12;
        }
    }
}
