#include "common.h"
/** Ship_OnFighterDestroyed @ 0x8010D734 (GAME.OVL) [confirmed]
 * Function absent from the index (starts right after Obj_CloneShip, ends at 0x8010DCC8). Mission_SpawnShip
 * installs it in Obj+0x50 (lui/addiu at 0x80097B6C) when scaleShift (Obj+0x0D) < 2, as an alternative to
 * Ship_OnDestroyed; Ship_ApplyDamage calls it via Obj+0x50 when hull drops below 1. Picks one of three deaths
 * (rand%3, forced to 0 if ext+0x6E == 10): 0 = delegates to Ship_OnDestroyed (0x8010D838); 1/2 = Obj_CloneShip +
 * release of the original via +0x4C, then Snd_PlayExplosion, Fx_SpawnShipExplosion and drift callback 0x8010DCCC
 * on +0x48.
 */

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern void Callback_Nop(void);
extern void Ship_OnDestroyed(void *);
extern void Ship_UpdateFighterDeathDrift(void *);
extern void Fx_StartShipSquash(void *, s32);
extern u8 *Obj_CloneShip(void *);
extern void Snd_PlayExplosion(void *, s32);
extern s32 Math_RandRange(s32, s32);
extern void Fx_SpawnDebrisPieces(void *, s32, void *, s32);
extern void Fx_SpawnSparks(void *, s32);
extern void Fx_SpawnShipExplosion(void *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void Math_NormalizeVector(s32 *, s32 *);
extern void OuterProduct12(s32 *, s32 *, s32 *);
extern void Model_GetRandomVertex(void *, s32 *);
extern s32 Fx_UsesAltExplosionColor(void *);
extern void Fx_AttachDamageTrail(void *, s32 *, s32);

extern s32 D_80058DB4;
extern s16 D_8011E164;
extern s32 D_8005695C;
extern s32 D_8011A088;
extern u8 *D_80115ED4;
extern s32 D_80058DA4;
extern s32 D_80058DA8;
extern s32 D_80058DAC;

void Ship_OnFighterDestroyed(u8 *ship) {
    s32 vtx[3];
    s32 v[3];
    s32 w[3];
    s16 flag;
    s16 r;
    s16 i;
    s16 n;
    u8 *pos;
    u8 *clone;

    flag = 0;
    if (D_80058DB4 != 0) {
        flag = D_8011E164 == 0;
    }
    if (FIELD(ship, u8 *, 0) != 0 && FIELD(FIELD(ship, u8 *, 0), s16, 0x6E) == 10) {
        r = 0;
    } else {
        D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
        r = (D_8005695C & 0x7FFFFFFF) % 3;
    }
    switch (r) {
    case 3:
        Fx_StartShipSquash(ship, 0);
        FIELD(ship, void *, 0x50) = Callback_Nop;
        return;
    case 0:
        FIELD(ship, void *, 0x50) = Ship_OnDestroyed;
        ((void (*)(void *))FIELD(ship, void *, 0x50))(ship);
        return;
    case 1:
        clone = Obj_CloneShip(ship);
        ((void (*)(void *))FIELD(ship, void *, 0x4C))(ship);
        ship = clone;
        pos = ship + 0x14;
        Snd_PlayExplosion(pos, FIELD(ship, s8, 0xD));
        Fx_SpawnDebrisPieces(ship, (s16)Math_RandRange(0, 4), pos, FIELD(ship, s8, 0xD));
        Fx_SpawnSparks(ship, Math_RandRange(1, 3));
        D_8011A088 = 1;
        Fx_SpawnShipExplosion(ship);
        FIELD(ship, void *, 0x50) = Callback_Nop;
        FIELD(ship, void *, 0x48) = Ship_UpdateFighterDeathDrift;
        FIELD(ship, s32, 0xB8) = Math_RandRange(30, 60);
        FIELD(ship, s32, 0x58) = 0;
        FIELD(ship, s16, 6) = Math_RandRange(-100, 100);
        FIELD(ship, s16, 8) = Math_RandRange(-100, 100);
        FIELD(ship, s16, 4) = Math_RandRange(-100, 100);
        FIELD(ship, s32, 0x2C) = (FIELD(ship, s32, 0x14) - FIELD(ship, s32, 0x20)) << 8;
        FIELD(ship, s32, 0x30) = (FIELD(ship, s32, 0x18) - FIELD(ship, s32, 0x24)) << 8;
        FIELD(ship, s32, 0x34) = (FIELD(ship, s32, 0x1C) - FIELD(ship, s32, 0x28)) << 8;
        FIELD(ship, s32, 0x54) = Math_ApproxDistance3(FIELD(ship, s32, 0x2C), FIELD(ship, s32, 0x30), FIELD(ship, s32, 0x34));
        if (flag) {
            v[0] = ((FIELD(ship, s32, 0x14) - FIELD(D_80115ED4, s32, 0x14)) >> 4) - D_80058DA4;
            v[1] = ((FIELD(ship, s32, 0x18) - FIELD(D_80115ED4, s32, 0x18)) >> 4) - D_80058DA8;
            v[2] = ((FIELD(ship, s32, 0x1C) - FIELD(D_80115ED4, s32, 0x1C)) >> 4) - D_80058DAC;
        } else {
            v[0] = (FIELD(ship, s32, 0x14) - FIELD(D_80115ED4, s32, 0x14)) >> 4;
            v[1] = (FIELD(ship, s32, 0x18) - FIELD(D_80115ED4, s32, 0x18)) >> 4;
            v[2] = (FIELD(ship, s32, 0x1C) - FIELD(D_80115ED4, s32, 0x1C)) >> 4;
        }
        Math_NormalizeVector(v, v);
        w[0] = Math_RandRange(-0x1000, 0x1000);
        w[1] = Math_RandRange(-0x1000, 0x1000);
        w[2] = Math_RandRange(-0x1000, 0x1000);
        Math_NormalizeVector(w, w);
        OuterProduct12(w, v, w);
        Math_NormalizeVector(w, w);
        Math_NormalizeVector(w, (s32 *)(ship + 0x2C));
        FIELD(ship, s32, 0x2C) = (FIELD(ship, s32, 0x2C) * FIELD(ship, s32, 0x54)) >> 12;
        FIELD(ship, s32, 0x30) = (FIELD(ship, s32, 0x30) * FIELD(ship, s32, 0x54)) >> 12;
        FIELD(ship, s32, 0x34) = (FIELD(ship, s32, 0x34) * FIELD(ship, s32, 0x54)) >> 12;
        n = Math_RandRange(1, 2);
        for (i = 0; i < n; i++) {
            Model_GetRandomVertex(ship, vtx);
            Fx_AttachDamageTrail(ship, vtx, Fx_UsesAltExplosionColor(ship));
        }
        goto fin;
    case 2:
        clone = Obj_CloneShip(ship);
        ((void (*)(void *))FIELD(ship, void *, 0x4C))(ship);
        ship = clone;
        pos = ship + 0x14;
        Snd_PlayExplosion(pos, FIELD(ship, s8, 0xD));
        Fx_SpawnDebrisPieces(ship, (s16)Math_RandRange(0, 4), pos, FIELD(ship, s8, 0xD));
        Fx_SpawnSparks(ship, Math_RandRange(1, 3));
        D_8011A088 = 1;
        Fx_SpawnShipExplosion(ship);
        FIELD(ship, void *, 0x50) = Callback_Nop;
        FIELD(ship, void *, 0x48) = Ship_UpdateFighterDeathDrift;
        FIELD(ship, s32, 0xB8) = Math_RandRange(30, 90);
        FIELD(ship, s32, 0x58) = 0;
        FIELD(ship, s16, 8) = Math_RandRange(-100, 100);
        FIELD(ship, s32, 0x2C) = (FIELD(ship, s32, 0x14) - FIELD(ship, s32, 0x20)) << 8;
        FIELD(ship, s32, 0x30) = (FIELD(ship, s32, 0x18) - FIELD(ship, s32, 0x24)) << 8;
        FIELD(ship, s32, 0x34) = (FIELD(ship, s32, 0x1C) - FIELD(ship, s32, 0x28)) << 8;
        FIELD(ship, s32, 0x54) = Math_ApproxDistance3(FIELD(ship, s32, 0x2C), FIELD(ship, s32, 0x30), FIELD(ship, s32, 0x34));
        Model_GetRandomVertex(ship, vtx);
        Fx_AttachDamageTrail(ship, vtx, Fx_UsesAltExplosionColor(ship));
    fin:
        FIELD(ship, s32, 0xFC) &= 0x7FFFFFFF;
        break;
    }
}
