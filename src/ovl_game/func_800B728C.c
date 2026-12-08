#include "common.h"
/** Collision_ShipVsShip @ 0x800B728C (GAME.OVL) [confirmed]
 * Skips if turret mode (8011E164) or the other ship has no type +0x160 / is not active; radius prefilter
 * max(+0xF8)*17/16, computes the player's probe points (8011D8A4/D8A8), then for each part (table 8005C9C4,
 * stride 0x3C, count 8005C9C0) with flag &2 Collision_ShipVsShipPart; on impact Collision_ResolveShipImpact,
 * flag +0x104|=4, sound 0x86.
 */

typedef struct Hull {
    s32 flags;
    u8 pad04[0xC];
    u16 partCount;
    u8 pad12[2];
    u8 *parts;
    u8 pad18[0x4C];
} Hull;

typedef struct Ship {
    u8 pad0[0xC];
    s8 active;
    u8 padD[7];
    s32 pos[3];
    s32 prev[3];
    s32 vel[3];
    u8 pad38[0xC0];
    s32 radius;
    s32 flagsFC;
    s32 flags100;
    s32 flags104;
    u8 pad108[0x3C];
    s32 *hits;
    u8 pad148[0x18];
    s16 type;
    u8 pad162[9];
    u8 hitIndex;
} Ship;

extern s16 g_TurretMode;
extern Hull D_8005C9B0[];
extern s16 D_80058DE4[];
extern Ship *g_PlayerShips;
extern Ship *D_80115ED8;
extern s32 D_8011D7A0[3];
extern u8 D_8011D7B4;
extern u8 D_8011D7B5;
extern s32 D_8011D828[3];
extern s32 D_8011D83C;
extern s32 D_8011D8A4;
extern s32 D_8011D8A8;

void Collision_GetProbePoints(s32 a, Ship *ship);
void Collision_ResolveShipImpact(Ship *a, Ship *b, s32 *c);
s32 Collision_ShipVsShipPart(Ship *a, Ship *b, u8 *part, s32 *hit);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
s16 Math_DotProduct(s32 *a, s32 *b);
void Math_NormalizeVector(s32 *a, s32 *b);
s32 Math_Sqrt(s32 v);
void Snd_PlayAtPosition(s32 *pos, s32 id);

void Collision_ShipVsShip(Ship *a, Ship *b) {
    s32 pt[4];
    s32 d[3];
    s32 r;
    s32 dist;
    Hull *hull;
    s32 *hit;
    u8 *part;
    u16 count;
    s16 i;
    s32 idx;

    if (g_TurretMode != 0 || b->type == 0 || b->active == 0 || (b->flagsFC & 0x10010) != 0x10000) {
        return;
    }
    r = b->radius;
    if (r < a->radius) {
        r = a->radius;
    }
    d[0] = b->pos[0] - a->pos[0];
    d[1] = b->pos[1] - a->pos[1];
    d[2] = b->pos[2] - a->pos[2];
    r = r + (r >> 4);
    if (!(d[0] < r && d[1] < r && d[2] < r)) {
        return;
    }
    hull = &D_8005C9B0[b->type];
    if ((hull->flags & 1) || (b->flags100 & 0x1000)) {
        if (r < Math_ApproxDistance3(d[0], d[1], d[2])) {
            return;
        }
        Collision_ResolveShipImpact(a, b, pt);
        b->flags104 = b->flags104 | 4;
        Snd_PlayAtPosition(a->pos, 0x86);
        return;
    }
    if (D_8011D7B4 != 0 && a == g_PlayerShips) {
        Collision_GetProbePoints(D_8011D8A4, a);
        D_8011D7B4 = 0;
    } else if (D_8011D7B5 != 0 && a == D_80115ED8) {
        Collision_GetProbePoints(D_8011D8A8, a);
        D_8011D7B5 = 0;
    }
    if ((b->flags100 & 0x800) || (b->flags104 & 0x80000)) {
        idx = b->hitIndex;
        count = 1;
        hit = b->hits + idx * 4;
        D_8011D83C |= 1;
        part = hull->parts + idx * 0x3C;
    } else {
        hit = b->hits;
        part = hull->parts;
        count = hull->partCount;
        D_8011D83C = 0;
    }
    if ((count << 16) > 0) {
        for (i = 0; ; ) {
            if ((*hit & 2) && Collision_ShipVsShipPart(a, b, part, hit)) {
                if (D_80058DE4[0] == 0 && D_80058DE4[-13] == 1) {
                    D_8011D828[0] = (a->pos[0] - a->prev[0]) - (b->pos[0] - b->prev[0]);
                    D_8011D828[1] = (a->pos[1] - a->prev[1]) - (b->pos[1] - b->prev[1]);
                    D_8011D828[2] = (a->pos[2] - a->prev[2]) - (b->pos[2] - b->prev[2]);
                    dist = Math_Sqrt(D_8011D828[0] * D_8011D828[0] + D_8011D828[1] * D_8011D828[1] + D_8011D828[2] * D_8011D828[2]);
                    D_8011D7A0[0] = a->pos[0] - b->pos[0];
                    D_8011D7A0[1] = a->pos[1] - b->pos[1];
                    D_8011D7A0[2] = a->pos[2] - b->pos[2];
                    Math_NormalizeVector(D_8011D7A0, D_8011D7A0);
                    if (Math_DotProduct(D_8011D7A0, D_8011D828) > 0 || dist < 0x400) {
                        a->vel[0] = a->vel[0] + ((D_8011D7A0[0] << 10) >> 5);
                        a->vel[1] = a->vel[1] + ((D_8011D7A0[1] << 10) >> 5);
                        a->vel[2] = a->vel[2] + ((D_8011D7A0[2] << 10) >> 5);
                    }
                }
                Collision_ResolveShipImpact(a, b, (s32 *)(part + 8));
                b->flags104 = b->flags104 | 4;
                Snd_PlayAtPosition(a->pos, 0x86);
                return;
            }
            part += 0x3C;
            i++;
            hit += 4;
            if (!(i < (s16)count)) {
                break;
            }
        }
    }
}
