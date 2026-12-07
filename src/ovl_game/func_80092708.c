/** Fx_ApplyShockwavePush @ 0x80092708 (GAME.OVL) [confirmed]
 * Verified: viewport ship (*(DAT_80058C98+4)): unit vector (ship - wave origin +0x14..) * 10000 >> 12 added to
 * velocity +0x2C/+0x30/+0x34; with probability 1/16 (LFSR &0xF==0) applies Ship_ApplyImpactSpin(ship, random
 * point +-0x100 around the ship, vector), saving/restoring +0x2C. Called by Fx_UpdateShockwave in state 1.
 */
#include "common.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Body {
    u8 pad0[0x14];
    Vec3 pos;
    u8 pad1[0xC];
    Vec3 vel;
} Body;

typedef struct World {
    s32 pad;
    Body *player;
} World;

extern World *D_80058C98;
extern s32 D_8005695C;

void Math_NormalizeVector(Vec3 *dst, Vec3 *src);
void Math_CopyVector(Vec3 *src, Vec3 *dst);
void Ship_ApplyImpactSpin(Body *body, Vec3 *impulse, Vec3 *dir);

void Fx_ApplyShockwavePush(Body *source) {
    Body *player;
    Vec3 dir;
    Vec3 impulse;
    Vec3 saved;
    s32 k = 10000;
    s32 v;

    player = D_80058C98->player;
    dir.x = player->pos.x - source->pos.x;
    dir.y = player->pos.y - source->pos.y;
    dir.z = player->pos.z - source->pos.z;
    Math_NormalizeVector(&dir, &dir);
    player->vel.x += (dir.x * k) >> 12;
    player->vel.y += (dir.y * k) >> 12;
    player->vel.z += (dir.z * k) >> 12;
    D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
    if ((D_8005695C & 0xF) == 0) {
        v = player->pos.x - 0x100;
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        v += D_8005695C & 0x1FF;
        impulse.x = v;
        v = player->pos.y;
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        v -= 0x100;
        v += D_8005695C & 0x1FF;
        impulse.y = v;
        v = player->pos.z;
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        v -= 0x100;
        v += D_8005695C & 0x1FF;
        impulse.z = v;
        Math_CopyVector(&player->vel, &saved);
        Ship_ApplyImpactSpin(player, &impulse, &dir);
        Math_CopyVector(&saved, &player->vel);
    }
}
