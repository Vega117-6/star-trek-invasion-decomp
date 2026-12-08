#include "common.h"
/** Ai_UpdateWeakSpot @ 0x800AB864 (GAME.OVL) [confirmed]
 * For each live projectile (list 8011A1E4) of others within < 1000 of the point: shield (Shield_SpawnHit) or
 * sparks, Ship_ApplyDamage on the parent ship with the projectile's data and Proj_Kill; closes (obj+0x4C) if the
 * parent ship dies.
 */

#define FIELD(p, t, off) (*(t *)((u8 *)(p) + (off)))

typedef void (*Fn)(void *);
void ApplyMatrixLV(void *m, void *v, s32 *out);
s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
s32 Math_RandRange(s32 lo, s32 hi);
void Shield_SpawnHit(void *ship, s32 *pos, s32 a);
void Fx_SpawnParticlesRandom(s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Fx_SpawnSparkBurst(s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Ship_ApplyDamage(void *ship, s32 a, void *pos, s32 *dir, s32 b, s32 c, s32 d);
void Proj_Kill(void *p);

extern s16 D_80058DCC;
extern void *D_8011A1E4;

void Ai_UpdateWeakSpot(void *obj) {
    s32 pos[3];
    s32 dir[3];
    void *ship;
    void *p;
    void *vec;

    ship = FIELD(obj, void *, 0x64);
    vec = (u8 *)obj + 0x54;
    if (FIELD(ship, s8, 0xC) == 0) {
        FIELD(obj, Fn, 0x4C)(obj);
        return;
    }
    ApplyMatrixLV((u8 *)ship + 0x10C, vec, pos);
    pos[0] += FIELD(ship, s32, 0x14);
    pos[1] += FIELD(ship, s32, 0x18);
    pos[2] += FIELD(ship, s32, 0x1C);
    p = D_8011A1E4;
    if (p != 0) {
        do {
            if (FIELD(p, u8, 0) != 0 && FIELD(p, void *, 0x10) != ship
                && Math_ApproxDistance3(pos[0] - FIELD(p, s32, 0x2C), pos[1] - FIELD(p, s32, 0x30),
                                        pos[2] - FIELD(p, s32, 0x34)) < 1000) {
                ((u8 *)ship + D_80058DCC)[0xA] = 1;
                if (FIELD(ship, s32, 0x38) > 0) {
                    Shield_SpawnHit(ship, pos, 0);
                } else {
                    Fx_SpawnParticlesRandom(pos, 0x114181, Math_RandRange(1, 5), 0x14, 0x186);
                    Fx_SpawnSparkBurst(pos, 0x14, 0, 0xFFFF, 0xF);
                }
                dir[0] = FIELD(p, s32, 0x2C) - FIELD(p, s32, 0x38);
                dir[1] = FIELD(p, s32, 0x30) - FIELD(p, s32, 0x3C);
                dir[2] = FIELD(p, s32, 0x34) - FIELD(p, s32, 0x40);
                Ship_ApplyDamage(ship, FIELD(p, s32, 0xC), (u8 *)p + 0x2C, dir, FIELD(p, s16, 0x50),
                                 FIELD(p, s16, 0x52), FIELD(p, u8, 1));
                Proj_Kill(p);
            }
            p = FIELD(p, void *, 0x68);
        } while (p != 0);
    }
}
