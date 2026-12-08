#include "common.h"
/** Ai_FireWeaponWithSpread @ 0x80084FF8 (GAME.OVL) [confirmed]
 * Weapon_TryFire with the B handler of weapon param_3 (table 8011C308 stride 0x34), then direction toward target
 * param_2 with random dispersion param_4 mask, projectile speed +0x44..4C >> param_6, lifetime +0x78 =
 * param_5/speed +-8. Callers Carrier_Update and Ai_UpdateCloakAttack (not common combat).
 */

#define RAND (D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5))
typedef struct { u8 pad[0x34]; } AiSlot;
typedef struct {
    u8 pad0[0x14];
    s32 pos[3];
} Ship;
typedef struct {
    u8 pad0[0x18];
    s32 rot[8];
    u8 pad38[0x44 - 0x38];
    s32 vel[3];
    u8 pad50[0x78 - 0x50];
    s8 life;
} Projectile;

extern s32 D_8005695C;
extern AiSlot *D_8011C308;

s32 Weapon_FindAiSecondarySlot(AiSlot *);
Projectile *Weapon_TryFire(void *, s32);
void Vec3_Sub(s32 *, s32 *, s32 *);
void Math_NormalizeVector(s32 *, s32 *);
void VectorNormal(s32 *, s32 *);
void Math_MatrixFromDirection(s32 *, s32 *);
void Math_CopyMatrixRot(s32 *, s32 *);
s32 Math_ApproxDistance3(s32, s32, s32);

void Ai_FireWeaponWithSpread(void *owner, Ship *target, s32 slot, s32 spread, s32 dist, s32 shift) {
    s32 dir[3];
    s32 mat[8];
    Projectile *p;
    s32 mask;
    s32 half;
    s32 r;
    s32 d;

    p = Weapon_TryFire(owner, Weapon_FindAiSecondarySlot(D_8011C308 + slot));
    if (p != 0) {
        Vec3_Sub(dir, target->pos, (s32 *)((u8 *)p + 0x2C));
        Math_NormalizeVector(dir, dir);
        mask = spread & 0x7FFFFFFF;
        dir[0] += (RAND & mask) - (spread >> 1);
        dir[1] += (RAND & mask) - (spread >> 1);
        dir[2] += (RAND & mask) - (spread >> 1);
        VectorNormal(dir, dir);
        p->vel[0] = dir[0] >> shift;
        p->vel[1] = dir[1] >> shift;
        p->vel[2] = dir[2] >> shift;
        Math_MatrixFromDirection(mat, dir);
        Math_CopyMatrixRot(mat, p->rot);
        d = Math_ApproxDistance3(p->vel[0], p->vel[1], p->vel[2]);
        if (d != 0) {
            d = dist / d;
            r = (RAND & 0x10) - 8;
            p->life = d + r;
        }
    }
}
