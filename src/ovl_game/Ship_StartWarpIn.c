#include "common.h"
/** Ship_StartWarpIn @ 0x800A0B18 (GAME.OVL) [confirmed]
 * Verified: flags +0xfc|=0x2000000 and +0x100|=0x400000, +0x48=Ship_UpdateWarpIn, pos = destination - Z
 * axis*800<<scale, Fx_SpawnGlow, Snd_Play(0x73); callers Script_WarpInObject and Ship_UpdateWarpJump.
 */

struct Ship;
typedef struct Info { u8 pad[0x1A]; u8 type; } Info;
typedef struct Obj { u8 pad0[0x50]; Info *info; } Obj;
typedef struct Target { u8 pad0[8]; s32 x, y, z; u16 rx, ry, rz; u8 pad1[2]; struct Ship *parent; } Target;
typedef struct Ship {
    Obj *obj; u8 pad0[9]; s8 scale; u8 pad1[6];
    s32 x, y, z;
    u8 pad3[0x28];
    void *update;
    u8 pad4[8];
    s32 arg0;
    s32 timeout;
    struct Ship *parent;
    u8 pad5[0x4C];
    s32 ax, ay, az;
    u8 pad6[0x44];
    s32 flags1, flags2;
    u8 pad7[8];
    u8 mat[4];
    s16 m00; s16 pad8[2]; s16 m10; s16 pad9[2]; s16 m20;
} Ship;
typedef struct ShipType { u8 pad[0x2D]; u8 glow; u8 pad2[0x16]; } ShipType;
extern ShipType *D_8011C2FC;
extern u8 Ship_UpdateWarpIn[];
void Fx_AddScreenFlash(s32, s32, s32);
void Fx_SpawnGlow(void *, s32);
void Math_CopyMatrixRot(void *, void *);
void Math_RotateMatrixYXZ(void *, s32, s32, s32);
void Math_SetIdentityMatrix(void *);
void Snd_Play(s32, s32);

void Ship_StartWarpIn(Ship *ship, Target *t, s32 a2, s32 a3) {
    s32 scale = 0x320;
    u8 glow = D_8011C2FC[ship->obj->info->type].glow;
    ship->flags1 |= 0x02000000;
    ship->flags2 |= 0x400000;
    ship->arg0 = a2;
    ship->timeout = 0x98967F;
    ship->update = Ship_UpdateWarpIn;
    ship->parent = t->parent;
    *(Target **)((u8 *)ship->obj + 0x54) = t;
    if (t->parent != 0) {
        ship->ax = t->parent->x;
        ship->ay = t->parent->y;
        ship->az = t->parent->z;
        Math_CopyMatrixRot((u8 *)t->parent + 0x10C, (u8 *)ship + 0x10C);
    } else {
        ship->ax = t->x;
        ship->ay = t->y;
        ship->az = t->z;
        Math_SetIdentityMatrix((u8 *)ship + 0x10C);
        Math_RotateMatrixYXZ((u8 *)ship + 0x10C, t->rx, t->ry, t->rz);
    }
    if (ship->scale >= 0) scale = 0x320 << ship->scale;
    ship->x = ship->ax - ship->m00 * scale;
    ship->y = ship->ay - ship->m10 * scale;
    ship->z = ship->az - ship->m20 * scale;
    if (a3 != 0) Fx_AddScreenFlash(0x50, 0x50, 0x50);
    Fx_SpawnGlow(&ship->x, glow);
    Snd_Play(0x73, 0xF);
}
