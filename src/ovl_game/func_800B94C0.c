#include "common.h"
/** Collision_ResolveShipImpact @ 0x800B94C0 (GAME.OVL) [confirmed]
 * Speed = max of the distance pos-prev (obj+0x14..0x1c minus +0x20..0x28) of the two ships; damage = (short +0xc
 * and +0xe of table g8011c2fc step 0x44 indexed by byte +0x1a of the ship record /8)*speed>>11 (>>15 if the
 * other has flag +0x104&0x400000 or +0x100<0) to Ship_ApplyDamage(...,2); then Pad_RumbleOnImpact,
 * Collision_BounceOffHull or push + Ship_ApplyImpactSpin; sole caller Collision_ShipVsShip.
 */

typedef struct ImpactRoot { void *obj; } ImpactRoot;
typedef struct ImpactDef { u8 pad[0x50]; void *def; } ImpactDef;
typedef struct ShipSlot {
    s32 flags;
    u8 pad4[0x10];
    u8 *obj;
    u8 pad18[4];
    u8 *obj2;
    u8 pad20[0x44];
} ShipSlot;

s32 Math_ApproxDistance3(s32, s32, s32);
s32 Math_RandRange(s32, s32);
void Math_NormalizeVector(s32 *, s32 *);
void Math_RotateMatrixYXZ(void *, s32, s32, s32);
void Math_SetIdentityMatrix(void *);
void Pad_RumbleOnImpact(void *);
void Player_DisableLockMode(s32);
void Ship_ApplyDamage(void *, void *, void *, s32 *, s32, s32, s32);
void Ship_ApplyImpactSpin(void *, void *, s32 *);
void Versus_AddKill(s32, s32);
void Collision_BounceOffHull(void *, void *, void *);
void Collision_PlayBumpFeedback(void *);
void Fx_AddScreenFlash(s32, s32, s32);
void Fx_SpawnSparkBurst(s32 *, s32, s32, s32, s32);

extern u8 D_8005BDA8[];
extern ShipSlot D_8005C9B0[];
extern s32 D_80116D90;
extern s32 D_8011D7B8;
extern s32 D_8011D7BC;
extern s32 D_8011D7C0;
extern s32 D_8011D880;
extern s32 D_8011D884;
extern s32 D_8011D888;
extern s16 D_8011DAF6;
extern u8 *D_8011E398[];
extern void *g_PlayerShips;
extern u8 *g_ShipTypes;

#define F32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define FP(p, o) (*(u8 **)((u8 *)(p) + (o)))

void Collision_ResolveShipImpact(void *a, void *b) {
    s32 vel[3];
    s32 vec[3];
    s32 bumped;
    u8 *slotObj;
    s16 h0;
    s16 h1;
    s32 side;
    s32 dist;
    s32 dist2;
    u8 *type;
    u8 *player;

    dist2 = 0;
    bumped = 0;
    type = g_ShipTypes + FP(FP(a, 0), 0x50)[0x1A] * 0x44;
    side = (s32)a != (s32)g_PlayerShips;
    player = D_8005BDA8 + side * 0x1C0;
    dist = Math_ApproxDistance3(F32(a, 0x14) - F32(a, 0x20), F32(a, 0x18) - F32(a, 0x24), F32(a, 0x1C) - F32(a, 0x28));
    if (b != 0) {
        dist2 = Math_ApproxDistance3(F32(b, 0x14) - F32(b, 0x20), F32(b, 0x18) - F32(b, 0x24), F32(b, 0x1C) - F32(b, 0x28));
    }
    if (dist < dist2) {
        dist = dist2;
    }
    if (dist != 0) {
        s32 m0;
        s32 m1;
        s32 r0;
        s32 r1;
        r0 = F16(type, 0xC) / 8;
        r1 = F16(type, 0xE) / 8;
        m0 = r0 * dist;
        m1 = r1 * dist;
        r0 = m0 >> 11;
        r1 = m1 >> 11;
        if ((F32(b, 0x104) & 0x400000) || F32(b, 0x100) < 0) {
            r0 = m0 >> 15;
            r1 = m1 >> 15;
        }
        Ship_ApplyDamage(a, ((ImpactDef *)((ImpactRoot *)a)->obj)->def, (u8 *)a + 0x14, (D_80116D90 = 1, vec), (s16)r0, (s16)r1, 2);
        if (D_8011DAF6 != 0 && F32(a, 0x3C) <= 0) {
            Versus_AddKill(side, -1);
        }
    }
    Pad_RumbleOnImpact(a);
    slotObj = D_8005C9B0[F16(b, 0x160)].obj;
    {
        u8 *e = FP(b, 0);
        if (e != 0) {
            u8 *f = FP(e, 0x50);
            if (f != 0 && *(s8 *)(FP(f, 0x1C) + 0xC) == 0x68) {
                bumped = 1;
            }
        }
    }
    if (F16(FP(slotObj, 0x30), 0) == 1 && !(F32(b, 0x100) & 0x1000)) {
        if (!bumped) {
            s32 dx = D_8011D880 >> 2;
            s32 dy = D_8011D884 >> 2;
            s32 dz = D_8011D888 >> 2;
            vel[0] = dx;
            vel[1] = dy;
            vel[2] = dz;
            vec[0] = D_8011D7B8 + dx;
            vec[1] = D_8011D7BC + dy;
            vec[2] = D_8011D7C0 + dz;
            Fx_SpawnSparkBurst(vec, 5, 0, 0x808080, 0xF);
            Collision_BounceOffHull(a, b, (u8 *)a + 0x2C);
        } else {
            goto copyPos;
        }
    } else {
        if (bumped) {
copyPos:
            F32(a, 0x14) = F32(a, 0x20);
            F32(a, 0x18) = F32(a, 0x24);
            F32(a, 0x1C) = F32(a, 0x28);
        }
        vec[0] = F32(a, 0x14) - F32(b, 0x14);
        vec[1] = F32(a, 0x18) - F32(b, 0x18);
        vec[2] = F32(a, 0x1C) - F32(b, 0x1C);
        Math_NormalizeVector(vec, vec);
        F32(a, 0x2C) += vec[0] * 8;
        F32(a, 0x30) += vec[1] * 8;
        F32(a, 0x34) += vec[2] * 8;
        vec[0] = F16(a, 0x110);
        vec[1] = F16(a, 0x116);
        vec[2] = F16(a, 0x11C);
        Ship_ApplyImpactSpin(a, (u8 *)b + 0x14, vec);
        vec[0] = F16(b, 0x110);
        vec[1] = F16(b, 0x116);
        vec[2] = F16(b, 0x11C);
        Ship_ApplyImpactSpin(b, (u8 *)a + 0x14, vec);
    }
    Collision_PlayBumpFeedback((u8 *)a + 0x14);
    if (F16(player, 0xC) == 1 && D_8011E398[side * 32] != b) {
        Player_DisableLockMode(side);
    }
    if (F32(b, 0x104) & 0x400000) {
        s32 *mat;
        s32 ra, rb;
        s32 s;
        vec[0] = F32(a, 0x14) - F32(b, 0x14);
        vec[1] = F32(a, 0x18) - F32(b, 0x18);
        vec[2] = F32(a, 0x1C) - F32(b, 0x1C);
        Math_NormalizeVector(vec, vec);
        vec[0] += Math_RandRange(-0x100, 0x100);
        vec[1] += Math_RandRange(-0x100, 0x100);
        vec[2] += Math_RandRange(-0x100, 0x100);
        s = Math_RandRange(0x32, 0xC8);
        F32(a, 0x2C) += (vec[0] * s) >> 9;
        F32(a, 0x30) += (vec[1] * s) >> 9;
        mat = (s32 *)((u8 *)a + 0xE0);
        F32(a, 0x34) += (vec[2] * s) >> 9;
        Math_SetIdentityMatrix(mat);
        ra = Math_RandRange(-0x800, 0x800);
        rb = Math_RandRange(-0x800, 0x800);
        Math_RotateMatrixYXZ(mat, ra, rb, Math_RandRange(-0x800, 0x800));
        F16(a, 0xF4) = 0x6400;
        Fx_AddScreenFlash(0xD2, 0xD2, 0xD2);
    }
}
