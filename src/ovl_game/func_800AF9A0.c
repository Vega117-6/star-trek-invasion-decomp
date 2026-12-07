/** Weapon_UpdateMineHoming @ 0x800AF9A0 (GAME.OVL) [confirmed]
 * Only id 0x14 (TRILITHIUM MINES) stopped and not loaded (from Weapon_UpdateProjectileEntity):
 * Ship_CollectInRange radius +0x0E<<3 and adds to velocity +0xAC.. a push TOWARD ships of another owner (weight
 * (R/8-dist)), friction 200/256, cap on the module from table +4 (the homing mines' cap).
 */
#include "common.h"

typedef struct MineDef {
    u8 pad0[4];
    u16 maxSpeed;
    u8 pad6[8];
    u16 range;
    u8 pad10[0x24];
} MineDef;

typedef struct Target {
    s32 *owner;
    s32 pad4[4];
    s32 x;
    s32 y;
    s32 z;
} Target;

typedef struct Mine {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
    s32 px;
    s32 py;
    s32 pz;
    u8 pad2c[0x80];
    s32 vx;
    s32 vy;
    s32 vz;
    u8 padb8[0x50];
    s32 team;
    u8 pad10c[0x5c];
    u8 type;
} Mine;

s32 Math_ApproxDistance3(s32, s32, s32);
s32 Ship_CollectInRange(void *, s32, void *, s32);
extern Target *D_80059AD8[];
extern MineDef *D_8011C308;

void Weapon_UpdateMineHoming(Mine *mine) {
    s32 v[3];
    MineDef *def;
    Target **p;
    Target *t;
    s32 n;
    s32 dist;
    s32 k;

    mine->x += mine->vx;
    mine->y += mine->vy;
    mine->z += mine->vz;
    mine->vx = ((mine->x - mine->px) * 200) >> 8;
    mine->vy = ((mine->y - mine->py) * 200) >> 8;
    mine->vz = ((mine->z - mine->pz) * 200) >> 8;
    def = &D_8011C308[mine->type];
    n = Ship_CollectInRange(mine, def->range << 3, D_80059AD8, 0);
    p = D_80059AD8;
    if (n > 0) {
        do {
            t = *p;
            if (t != (Target *)mine) {
                if (t->owner != 0 && mine->team != t->owner[0x50 / 4]) {
                    v[0] = (t->x - mine->x) >> 6;
                    v[1] = ((*p)->y - mine->y) >> 6;
                    v[2] = ((*p)->z - mine->z) >> 6;
                    dist = Math_ApproxDistance3(v[0], v[1], v[2]);
                    k = (def->range >> 3) - dist;
                    v[0] = (v[0] * k) / dist;
                    v[1] = (v[1] * k) / dist;
                    v[2] = (v[2] * k) / dist;
                    mine->vx += v[0] >> 6;
                    mine->vy += v[1] >> 6;
                    mine->vz += v[2] >> 6;
                }
            }
            n--;
            p++;
        } while (n > 0);
    }
    dist = Math_ApproxDistance3(mine->vx, mine->vy, mine->vz);
    k = def->maxSpeed;
    if (k < dist) {
        mine->vx = (mine->vx * k) / dist;
        mine->vy = (mine->vy * def->maxSpeed) / dist;
        mine->vz = (mine->vz * def->maxSpeed) / dist;
    }
}
