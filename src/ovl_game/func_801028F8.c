/** Turret_ComputeLeadAim @ 0x801028F8 (GAME.OVL) [confirmed]
 * Renamed: only caller Turret_FireLeadShotAtPlayer 800D0AEC; predicted position = pos + (pos - previous pos
 * +0x20) normalized * distance * 10 (20 if the speed is below 3/4 of 8011FD98), direction with +-0x40 noise per
 * axis, returns distance/factor. This is not ship AI.
 */
#include "common.h"

typedef struct Vec3 { s32 x, y, z; } Vec3;
typedef struct Vec4 { s32 x, y, z, w; } Vec4;
typedef struct Info { u8 pad[0x2C]; s32 f2C; } Info;
typedef struct Turret {
    Info *info;
    u8 pad[0x10];
    Vec4 pos;
} Turret;

extern s32 D_8011FD98;
extern s32 D_8005695C;
void Vec3_Sub();
s32 Math_ApproxDistance3();
void VectorNormal();
void Vec3_SubInPlace();
void Math_NormalizeVector();

s32 Turret_ComputeLeadAim(Vec3 *target, Turret *t, Vec3 *out) {
    Vec4 p;
    Vec3 n;
    s32 step;
    s32 dist;

    if (t->info->f2C >= (D_8011FD98 * 3) >> 2) {
        step = 10;
    } else {
        step = 20;
    }
    Vec3_Sub(&p, &t->pos, &t->pos.w);
    dist = Math_ApproxDistance3(p.x, p.y, p.z) * step;
    VectorNormal(&p, &n);
    p = t->pos;
    p.x += (n.x * dist) >> 12;
    p.y += (n.y * dist) >> 12;
    p.z += (n.z * dist) >> 12;
    dist = Math_ApproxDistance3(target->x - p.x, target->y - p.y, target->z - p.z);
    Vec3_SubInPlace(&p, target);
    Math_NormalizeVector(&p, out);
    out->x += ((D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5)) & 0x7F) - 0x40;
    out->y += ((D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5)) & 0x7F) - 0x40;
    out->z += ((D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5)) & 0x7F) - 0x40;

    return dist / step;
}
