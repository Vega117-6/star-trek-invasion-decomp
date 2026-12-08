#include "common.h"
/** Borg_UpdateSphere @ 0x80106310 (GAME.OVL) [confirmed]
 * Update (+0x48) of the spheres: advances by dir(+0xAC..B4)*3000>>12 per frame, timer +0xB8 (90); within 80000
 * of the player Ship_ApplyDamage 30, flash, sparks, explosion cluster, shake, then +0x50; when the timer expires
 * calls +0x50 with no effects.
 */

typedef struct Obj {
    u8 pad0[0x14];
    s32 x, y, z;
    u8 pad1[0x50 - 0x20];
    void (*onDestroyed)(void *);
    u8 pad2[0xAC - 0x54];
    s32 vx, vy, vz;
    s32 timer;
} Obj;

extern Obj *D_80115ED4;
extern void Cam_StartShake(s32, s32);
extern void Fx_AddScreenFlash(s32, s32, s32);
extern void Fx_CreateExplosionCluster(void *, s32, s32, s32);
extern void Fx_SpawnExplosionAtPoint(void *, s32, s32);
extern void Fx_SpawnExplosionFlash(void *, s32, s32, s32);
extern void Fx_SpawnSparkBurst(void *, s32, s32, s32, s32);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void Ship_ApplyDamage(void *, s32, void *, s32 *, s32, s32, s32);

void Borg_UpdateSphere(Obj *self) {
    s32 d[3];
    s32 dx, dy, dz;
    s32 ax, ay;
    Obj *player; s32 lim;
    void *pos;

    self->x += (self->vx * 3000) >> 12;
    self->y += (self->vy * 3000) >> 12;
    self->z += (self->vz * 3000) >> 12;
    self->timer = self->timer - 1;
    if (self->timer > 0) {
        player = D_80115ED4;
        dx = player->x - self->x;
        d[0] = dx;
        dy = player->y - self->y;
        d[1] = dy;
        dz = player->z - self->z;
        lim = 0x13880;
        d[2] = dz; if ((__builtin_abs(dx) | __builtin_abs(dy) | __builtin_abs(dz)) > lim) return;
        if (Math_ApproxDistance3(dx, dy, dz) > lim) return;
        player = D_80115ED4; pos = &self->x;
        Ship_ApplyDamage(player, 0, pos, d, 30, 30, 0);
        Fx_AddScreenFlash(0x70, 0x70, 0x70);
        Fx_SpawnSparkBurst(pos, 0x96, 0x100, 0xFFFF, 15);
        Fx_SpawnExplosionAtPoint(pos, 0, 0x808080);
        Fx_SpawnExplosionFlash(pos, 0, 0x54EEF0, 0x54CAFF);
        Fx_CreateExplosionCluster(pos, 30, 3000, 25);
        Cam_StartShake(6, 10);
    }
    self->onDestroyed(self);
}
