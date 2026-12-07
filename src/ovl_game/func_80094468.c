/** Ai_FireTurretAtSet @ 0x80094468 (GAME.OVL) [confirmed]
 * Randomly picks a type-1 hardpoint (psVar6[9]==1, table 8005C9EC) of the ship, transforms it to world space
 * and, for each live member of set param_2[1] (Mission_CollectSetAlive) within range *param_2 and in the cone
 * (dot > 300), calls Weapon_StartTurretBurst. Only caller Ai_UpdateScriptedFire.
 */
#include "common.h"

int abs(int);
typedef struct Target { u8 pad0[0xC]; s8 alive; u8 pad1[7]; s32 x; s32 y; s32 z; } Target;
typedef struct Entity { u8 pad0[0x1C]; Target *target; } Entity;
typedef struct Part { u8 pad0[8]; s32 x; s32 y; s32 z; u8 pad1[0x3C - 0x14]; } Part;
typedef struct Turret {
    s16 x; s16 y; s16 z; s16 pad6;
    s16 aim[4];
    s16 partIdx; s16 state;
} Turret;
typedef struct ShipDef {
    u8 pad0[0x14];
    Part *parts;
    u8 pad1[0x36 - 0x18];
    s16 turretCount;
    s32 pad38;
    Turret *turrets;
    u8 pad2[0x64 - 0x40];
} ShipDef;
typedef struct Ship {
    u8 pad0[0xD];
    s8 scale;
    u8 pad1[2];
    s32 pad10;
    s32 x; s32 y; s32 z;
    u8 pad2[0x10C - 0x20];
    s32 matrix[1];
    u8 pad3[0x160 - 0x110];
    s16 defIdx;
} Ship;
typedef struct Weapon { s32 range; s32 targets; u8 pad[0x16 - 8]; s16 burst; } Weapon;

extern ShipDef D_8005C9B0[];
extern Entity *D_80059AD8[];

s32 Math_RandRange(s32, s32);
void ApplyMatrixLV(void *, s32 *, s32 *);
void ApplyMatrix(void *, void *, s32 *);
s32 Mission_CollectSetAlive(s32, Entity **);
void Math_NormalizeVector(s32 *, s32 *);
s32 Math_DotProduct(s32 *, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);
void Weapon_StartTurretBurst(void *, void *, void *, s16);

void Ai_FireTurretAtSet(Ship *ship, Weapon *weapon) {
    s32 pos[3];
    s32 dir[3];
    s32 axis[3];
    s32 local[3];
    ShipDef *def;
    Turret *t;
    s16 lim;
    s32 scale;
    s32 *lp, *pp;
    s32 i, count, pick, found, shift, cnt;
    Entity *e;

    def = &D_8005C9B0[ship->defIdx];
    count = 0;
    t = def->turrets;
    lim = def->turretCount;
    for (i = 0; i < lim; i++) {
        if (t->state != 1) { t++; continue; }
        count++;
        t++;
    }
    if (count >= 2) count = Math_RandRange(1, count);
    pick = count;
    count = 0;
    t = def->turrets;
    lim = def->turretCount;
    for (i = 0; i < lim; i++) {
        if (t->state == 1) {
            count++;
            if (count == pick) break;
        }
        t++;
    }
    {
        Part *p = &def->parts[t->partIdx];
        s32 pz, tz;
        scale = ship->scale;
        local[0] = p->x + t->x;
        local[1] = p->y + t->y;
        lp = local;
        pp = pos;
        tz = t->z;
        pz = p->z;
        shift = abs(scale);
        local[2] = pz + tz;
    }
    ApplyMatrixLV(&ship->matrix, lp, pp);
    if (ship->scale >= 0) {
        pos[0] = pos[0] << shift;
        pos[1] = pos[1] << shift;
        pos[2] = pos[2] << shift;
    } else {
        pos[0] = pos[0] >> shift;
        pos[1] = pos[1] >> shift;
        pos[2] = pos[2] >> shift;
    }
    pos[0] = pos[0] + ship->x;
    pos[1] = pos[1] + ship->y;
    pos[2] = pos[2] + ship->z;
    cnt = Mission_CollectSetAlive(weapon->targets, D_80059AD8);
    for (i = 0; i < cnt; i++) {
        e = D_80059AD8[i];
        if (e->target != 0 && e->target->alive != 0) {
            dir[0] = e->target->x - pos[0];
            dir[1] = e->target->y - pos[1];
            dir[2] = e->target->z - pos[2];
            Math_NormalizeVector(dir, dir);
            ApplyMatrix(&ship->matrix, t->aim, axis);
            if (Math_DotProduct(dir, axis) >= 0x12D) {
                if (Math_ApproxDistance3(pos[0] - e->target->x, pos[1] - e->target->y, pos[2] - e->target->z) < weapon->range) {
                    Weapon_StartTurretBurst(t, ship, e->target, weapon->burst);
                }
            }
        }
    }
}
