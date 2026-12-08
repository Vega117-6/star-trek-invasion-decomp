#include "common.h"
/** Borg_UpdateSecondaryEscapeBlast @ 0x8010815C (GAME.OVL) [confirmed]
 * Second wavefront created by Borg_UpdateEscapeBlastWave starting from node 5 and initially aimed at node 0x31.
 * Follows the tube nodes with jumps 5->0x31->0x32 and 0x35->0x36->0x0C. If it reaches the player within 40000
 * units it deals 10000 damage and removes itself.
 */

typedef struct Vec4 {
    s32 a, b, c, d;
} Vec4;

typedef struct Ship {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x18];
    s32 hitA;
    s32 hitB;
} Ship;

typedef struct Borg {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad20[0x2C];
    void (*onArrive)(struct Borg *);
    u8 pad50[4];
    s32 stateA;
    s32 stateB;
    s32 speed;
    u8 pad60[0x4C];
    s32 targetX, targetY, targetZ;
    u8 padB8[0x58];
    s16 dirX;
    u8 pad112[4];
    s16 dirY;
    u8 pad118[4];
    s16 dirZ;
} Borg;

extern struct { s16 value; } D_8005BD5A;
extern s32 D_8011FD98;
extern s32 D_800569BC;
extern u16 D_8011DDB2;
extern Vec4 D_8006CF38;
extern Ship *D_80115ED4;
extern s16 D_80058DEE[];

s32 Math_ApproxDistance3(s32, s32, s32);
void Borg_AlignToExitWaypoint(Borg *);
void Borg_SpawnEscapeExplosion(Borg *, s32);
void Fx_AddScreenFlash(s32, s32, s32);
void Ship_ApplyDamage(Ship *, s32, s32 *, Vec4 *, s32, s32, s32);

void Borg_UpdateSecondaryEscapeBlast(Borg *o) {
    Vec4 hitDir = D_8006CF38;
    s32 a, b, step, div, dist, mx, my, mz;

    if (D_8005BD5A.value == 2) {
        step = (D_8011FD98 >> 8) - (D_8011FD98 >> 11) + o->speed;
    } else {
        step = (D_8011FD98 >> 8) - (D_8011FD98 >> 10) + o->speed;
    }
    mx = o->dirX * step;
    my = o->dirY * step;
    mz = o->dirZ * step;
    o->x += mx >> 12;
    o->y += my >> 12;
    o->z += mz >> 12;

    if (D_8005BD5A.value == 2) {
        div = 7;
    } else {
        div = 10;
    }
    if (D_800569BC % div == 0) {
        o->speed += 3;
    }

    dist = Math_ApproxDistance3(o->x - o->targetX, o->y - o->targetY, o->z - o->targetZ);
    if (dist < 0x1B58) {
        if (o->stateA == 5 && o->stateB == 0x31) {
            o->stateA = o->stateB;
            o->stateB = 0x32;
        } else if (o->stateA == 0x35 && o->stateB == 0x36) {
            o->stateA = o->stateB;
            o->stateB = 0xC;
        } else if (o->stateB == 0xC) {
            o->onArrive(o);
            return;
        } else {
            o->stateA++;
            o->stateB++;
        }
        Borg_AlignToExitWaypoint(o);
    }

    if ((u16)(D_8011DDB2 - 6) >= 6) {
        if (D_800569BC & 7) {
            Borg_SpawnEscapeExplosion(o, 1);
        }
        dist = Math_ApproxDistance3(D_80115ED4->x - o->x, D_80115ED4->y - o->y, D_80115ED4->z - o->z);
        if (dist <= 0x9C3F) {
            if (D_80058DEE[0] != 0) {
                D_80058DEE[0] = 0;
                o->speed = 0;
                D_80115ED4->hitA = 10;
                D_80115ED4->hitB = 10;
                Ship_ApplyDamage(D_80115ED4, 0, &D_80115ED4->x, &hitDir, 10000, 10000, 0);
                D_80058DEE[0] = 1;
            } else {
                o->speed = 0;
                D_80115ED4->hitA = 10;
                D_80115ED4->hitB = 10;
                Ship_ApplyDamage(D_80115ED4, 0, &D_80115ED4->x, &hitDir, 10000, 10000, 0);
            }
            o->onArrive(o);
        } else if (dist <= 0x1387F) {
            Fx_AddScreenFlash(7, 5, 0);
        }
    }
}
