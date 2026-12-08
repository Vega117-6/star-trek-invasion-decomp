#include "common.h"
/** Weapon_FireProjectilePrimary @ 0x800B3354 (GAME.OVL) [confirmed]
 * Fire handler (+0) assigned by Weapon_BuildPrimaryList to slots PRESSOR BEAM, TYPE-10 PHASER, PULSE PHASER,
 * ENHANCED PULSE PHASER, POLARON BEAM, CHARGED POLARON BEAM, ENHANCED POLARON BEAM, DISRUPTOR, PULSE DISRUPTOR,
 * ANTIMATTER SALVO, PLASMA BURST; for each hardpoint of the class (+0x28, count +0x2C) that mounts the weapon
 * calls Projectile_SpawnFromTemplate (0x800B3618) and Fx_SpawnMuzzleFlash; id 0xC with ship+0x104&0x20 diverts
 * to Weapon_FireSpreadVolley; WeaponType_CanFire for non-player ships; alternates slot+0xC.
 */

typedef struct { s32 x, y, z, pad; } Vec;
typedef struct { s16 vx, vy, vz, pad; } SVec;
typedef struct { u8 b0; u8 sfxProj; u8 sfx; u8 pad3; s32 flashA; s32 flashB; s32 padC; } WeaponFx;
typedef struct { u8 pad0[0xC]; s32 valid; } ProjTemplate;
typedef struct { u32 mask; u8 pad4[0xC]; } Hardpoint;
typedef struct { u8 pad0[0x28]; Hardpoint *hardpoints; u8 numHardpoints; u8 fxSet; u8 pad2E[0x16]; } ShipClass;
typedef struct { u8 pad0[0xC8]; s16 classIdx; } ShipModel;
typedef struct { u8 pad0[0xA0]; s32 shots; u8 padA4[0x118]; s16 toggle; } PlayerState;
typedef struct { ShipModel *model; u8 pad4[0x10]; u8 pos[0xE8]; u32 flags; u8 pad100[4]; u32 flags2; } Ship;
typedef struct { u8 pad0[8]; s32 type; s16 phase; s16 cost; } Weapon;
typedef struct { u8 pad0[0x98]; s16 f98; s16 f9A; } GameCfg;
typedef struct { s16 x, y; } Pt;

extern GameCfg *g_CurrentCamera;
extern PlayerState D_8005BDA8;
extern PlayerState D_8005BF68;
extern ProjTemplate D_80116D28[];
extern ProjTemplate D_80116CE8[];
extern ProjTemplate D_80116C68[];
extern ProjTemplate D_80116CA8[];
extern Ship *g_PlayerShips;
extern Ship *D_80115ED8;
extern ShipClass *g_ShipTypes;
extern WeaponFx *D_80116B5C[];
extern s16 D_80058DCA;
extern s32 D_8005BCF8;
extern s16 D_8005BD64;
extern Pt D_80116D80[];
extern Pt D_80116D68[];
extern Pt D_80116D74[];

void Weapon_FirePlasmaBurstVolley(Ship *ship);
s32 WeaponType_CanFire(s32 type);
void Snd_PlayAtPosition(void *pos, s32 sfx);
void Ship_GetHardpointPos(Ship *ship, s32 idx, Vec *out);
void Projectile_SpawnFromTemplate(Ship *ship, SVec *pos, s32 type, s32 sfx, ProjTemplate *tpl);
void Fx_SpawnMuzzleFlash(Ship *ship, Vec *pos, s32 a, s32 b);
void Fx_SpawnScreenFlare(Pt *pt, s32 a, s32 b, s32 player);

void Weapon_FireProjectilePrimary(Ship *ship, Weapon *w) {
    Vec pos;
    SVec sv;
    u8 fired[4];
    s32 isLocal;
    s32 player;
    PlayerState *ps;
    ProjTemplate *tpls;
    ShipClass *cls;
    WeaponFx *fx;
    Hardpoint *hp;
    ProjTemplate *tpl;
    s32 i;
    s32 side;
    s32 off;
    s32 idx;
    s16 t;

    isLocal = 0;
    if (g_CurrentCamera->f98 == 0) {
        u32 m = ship->flags & 0x60000;
        isLocal = m != 0;
    }
    if (ship->flags & 0x20000) {
        player = 0;
        ps = &D_8005BDA8;
    } else if (ship->flags & 0x40000) {
        player = 1;
        ps = &D_8005BF68;
    } else {
        player = 0;
        ps = 0;
    }
    if (ps != 0) {
        ps->shots -= w->cost;
    }
    *(s32 *)fired = 0;
    switch (w->type) {
    case 12:
        if (ship->flags2 & 0x20) {
            Weapon_FirePlasmaBurstVolley(ship);
            return;
        }
        tpls = D_80116CA8;
        break;
    case 4:
        t = ps->toggle;
        tpls = D_80116D28;
        if (t != 0) {
            tpls = D_80116CE8;
        }
        ps->toggle = t ^ 1;
        break;
    case 8:
        tpls = D_80116C68;
        break;
    default:
    dflt:
        tpls = D_80116CA8;
        break;
    }
    if (ship != g_PlayerShips && ship != D_80115ED8) {
        if (WeaponType_CanFire(w->type) == 0) {
            return;
        }
    }
    if (ship->model == 0) {
        return;
    }
    cls = &g_ShipTypes[ship->model->classIdx];
    fx = D_80116B5C[cls->fxSet];
    hp = cls->hardpoints;
    Snd_PlayAtPosition(ship->pos, fx[w->type].sfx);
    for (i = 0; i < cls->numHardpoints; i++, hp++) {
        if (hp->mask & (1 << w->type)) {
            Ship_GetHardpointPos(ship, i, &pos);
            sv.vx = pos.x;
            sv.vy = pos.y;
            sv.vz = pos.z;
            if (sv.vz > 0) {
                if (sv.vx < -300) {
                    side = 0;
                } else if (sv.vx >= 301) {
                    side = 2;
                } else {
                    side = 1;
                }
            } else {
                side = 3;
            }
            tpl = &tpls[side];
            if (tpl->valid >= 0) {
                fired[side] = 1;
                Projectile_SpawnFromTemplate(ship, &sv, w->type, fx[w->type].sfxProj, tpl);
                if (!isLocal || D_80058DCA >= 2) {
                    Fx_SpawnMuzzleFlash(ship, &pos, fx[w->type].flashA, fx[w->type].flashB);
                }
                if (ps != 0) {
                    ps->shots++;
                }
            }
        }
    }
    if (isLocal && g_CurrentCamera->f9A == 0) {
        if (D_8005BCF8 == 250) {
            if (player == 1) {
                if (D_8005BD64 == player) {
                    off = 108;
                } else {
                    off = 60;
                }
            } else {
                off = -25;
            }
        } else {
            off = 0;
        }
        if (D_80058DCA == 1) {
            idx = 0;
        } else if (D_8005BD64 == 0) {
            idx = 2;
        } else {
            idx = 1;
        }
        if (fired[1]) {
            D_80116D80[idx].y -= off;
            Fx_SpawnScreenFlare(&D_80116D80[idx], fx[w->type].flashA, fx[w->type].flashB, player);
            D_80116D80[idx].y += off;
        }
        if (fired[0]) {
            D_80116D68[idx].y -= off;
            Fx_SpawnScreenFlare(&D_80116D68[idx], fx[w->type].flashA, fx[w->type].flashB, player);
            D_80116D68[idx].y += off;
        }
        if (fired[2]) {
            D_80116D74[idx].y -= off;
            Fx_SpawnScreenFlare(&D_80116D74[idx], fx[w->type].flashA, fx[w->type].flashB, player);
            D_80116D74[idx].y += off;
        }
    }
    w->phase = (w->phase + 1) & 1;
}
