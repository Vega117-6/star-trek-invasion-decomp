#include "common.h"
/** Carrier_Update @ 0x8011123C (GAME.OVL) [confirmed]
 * Callback +0x48 of the controller: if the ship dies or the player is missing calls Obj_Destroy/Ai_FinishOrder;
 * state machine on +0x71 (opening of bays with Obj_SetNodeSpin and levels 4000/0, wait 5, fighter launch 6 with
 * Carrier_LaunchFightersFromBays, wait 7, projectile burst class 8 state 8, bay beams 9-10 with
 * Carrier_FireBayBeam and Beam_FireAtTarget) and, without fighters (+0x76), Tractor_CreateLink within 40000 or
 * Ai_FireWeaponWithSpread weapon 0x13; event 0x2E when fighters are finished.
 */

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 pad0[0x18];
    s16 glow[6];
    u8 pad24[4];
    s32 speed28;
    u8 pad2C[0x50 - 0x2C];
    s32 id;
    u8 pad54[0xC8 - 0x54];
    s16 typeIdx;
    s16 beamWidth;
} ShipInfo;

typedef struct {
    u8 pad0[0x44];
} ShipType;

typedef struct {
    u8 pad0[4];
    u32 *flags;
} NodeHolder;

typedef struct Ship {
    ShipInfo *info;
    u8 pad4[8];
    s8 active;
    u8 padD[5];
    s16 bars;
    s32 pos[3];
    u8 pad20[0x100 - 0x20];
    s32 flags100;
    s32 flags;
    u8 pad108[4];
    MATRIX mat;
    u8 pad12C[0x144 - 0x12C];
    NodeHolder *nodes;
} Ship;

typedef struct {
    s32 pad0;
    u8 pad4[0x18];
    struct Ship *ship;
} Ref;

typedef struct {
    u8 pad0[0xA0];
    s32 a0;
    s32 a4;
    u8 pad8[0xC8 - 0xA8];
    s32 c8;
    u8 padCC[0xD4 - 0xCC];
    s32 d4;
} Beam;

typedef struct {
    u8 pad0[0x10];
    Ship *ship;
    Ref *ref14;
    Ref *ref18;
    u8 pad1C;
    u8 state;
    u8 next;
    u8 b1F;
    u16 timer;
    u8 failed;
    u8 charge;
    Beam *beams[5];
    u16 timer2;
    u8 launches;
    u8 announce;
    u8 aimed;
} CarrierState;

typedef struct {
    u8 pad0[0x54];
    CarrierState st;
} CarrierCtl;

typedef struct {
    u8 pad0[0x240];
    u16 speedBonus;
} Global308;

typedef struct {
    u8 pad0[0xB0];
    u8 projType;
    u8 tmpl;
} ProjCfg;

extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern ShipType *g_ShipTypes;
extern u8 D_80121188;
extern s32 D_8012118C;
extern ProjCfg *D_80116B70;
extern Global308 *D_8011C308;

#define AI_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

void Obj_Destroy(void *o);
void Carrier_UpdateGlow(Ship *s);
void Ai_FinishOrder(Ship *s);
s32 Ai_CountShipsOnSide(s32 side);
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
void Carrier_CheckBaysDestroyed(Ship *s, CarrierState *st);
s32 Ship_GetDistance(Ship *a, Ship *b);
void Ship_GetNthHardpointOfType(Ship *s, ShipType *t, s32 type, VECTOR *out, s32 n, s32 f);
void Tractor_CreateDamageLink(Ship *s, VECTOR *v, Ship *t, s32 w, s32 w2, s32 a, s32 b);
void Ai_FireWeaponWithSpread(Ship *s, Ship *t, s32 w, s32 spread, s32 dist, s32 b);
void Obj_SetNodeSpin(Ship *s, s32 node, s32 dir, s32 speed);
void Vec3_Sub(void *out, void *a, void *b);
void Vec3_AddInPlace(void *v, void *a);
s32 Ai_SteerTowards(Ship *s, VECTOR *v, s32 a, s32 b, s32 c);
s32 Carrier_LaunchFightersFromBays(Ship *s);
void Fx_AddScreenFlash(s32 r, s32 g, s32 b);
void Ai_MoveShip(Ship *s, s32 a);
void Carrier_SpawnBoltSparkJets(Ship *s);
s32 Ship_HasHardpointAmmo(Ship *s, s32 type, s32 n);
void Ship_LocalToWorldScaled(Ship *s, VECTOR *in, VECTOR *out, s32 f);
void Math_NormalizeVector(void *in, void *out);
void Math_MatrixFromDirection(MATRIX *m, VECTOR *d);
s32 Obj_GetSpeed(Ship *s);
void *Proj_FireFromShip(Ship *s, MATRIX *m, MATRIX *dir, s32 type, s32 speed, s16 *pos, s32 a, s32 b);
void Projectile_ApplyTemplate(Ship *s, void *p, MATRIX *dir, s32 type, s32 tmpl, ProjCfg *cfg);
void Ship_ScaleByModelShift(Ship *s, VECTOR *v);
u16 *Fx_SpawnMuzzleFlash(Ship *s, VECTOR *v, s32 a, s32 b);
Beam *Carrier_FireBayBeam(Ship *s, ShipType *t, s32 bay);
s32 Carrier_UpdateBayBeam(Ship *s, Beam **b, VECTOR *pos, s32 bay, CarrierState *st);
s32 Math_RandRange(s32 lo, s32 hi);
void Fx_QueueGlowDisc(VECTOR *pos, s32 size, s32 a, s32 b);
void Ship_UnscaleByModelShift(Ship *s, VECTOR *v);
void ApplyTransposeMatrixLV(MATRIX *m, void *in, void *out);
void Vec3_Zero(VECTOR *v);
Beam *Beam_FireAtTarget(Ship *s, VECTOR *v, Ship *t, VECTOR *d, s32 a, s32 b, s32 c, s32 e);
void Beam_Kill(Beam *b);

void Carrier_Update(CarrierCtl *ctl) {
    VECTOR v;
    VECTOR d;
    s16 sv[4];
    MATRIX m;
    Ship *ship;
    CarrierState *st;
    ShipType *type;
    Ship *target;
    u8 count;
    s32 dist;
    s32 flags;
    s32 n;
    u8 done;
    s32 k;
    s32 one;
    s32 r;
    s32 g;
    ProjCfg *cfg;
    Global308 *gl;
    u8 *p;
    u16 *fx;

    ship = ctl->st.ship;
    st = &ctl->st;
    if (ship->active == 0) {
        Obj_Destroy(ctl);
        return;
    }
    Carrier_UpdateGlow(ship);
    type = &g_ShipTypes[ship->info->typeIdx];
    if (!(ship->flags100 & 0x40)) {
        return;
    }
    if (D_80121188 == 0) {
        return;
    }
    target = ctl->st.ref18->ship;
    if (target == NULL || ctl->st.ref14->ship == NULL) {
        Ai_FinishOrder(ship);
        Obj_Destroy(ctl);
        return;
    }
    count = Ai_CountShipsOnSide(1);
    if (count == 0 && ctl->st.announce != 0) {
        Mission_PostShipEvent(ship->info->id, 0x2E, 0, 0, 0);
        ctl->st.announce = 0;
    }
    if (st->state == 0) {
        if (st->failed == 0) {
            if ((AI_RAND() & 0x7F) == 0x40) {
                Carrier_CheckBaysDestroyed(ship, st);
                st->state = 1;
                st->next = 0;
                if (count == 0) {
                    st->next = 6;
                } else {
                    switch (g_FrameCounter & 3) {
                    case 0:
                        st->state = 5;
                        st->timer2 = 120;
                        break;
                    case 1:
                        st->timer = 0;
                        st->next = 8;
                        st->charge = 0;
                        st->aimed = 0;
                        break;
                    case 2:
                        st->next = 9;
                        break;
                    case 3:
                        st->timer = 300;
                        st->next = 7;
                        break;
                    }
                }
            }
        } else {
            dist = Ship_GetDistance(ship, target);
            ship->flags |= 0x800;
            if (dist <= 124999) {
                ship->flags |= 0x1000;
                if (dist < 40000) {
                    if (D_8012118C == 0) {
                        D_8012118C = 300;
                        Ship_GetNthHardpointOfType(ship, type, 0x14, &v, 0, 0);
                        Tractor_CreateDamageLink(ship, &v, target, ship->info->beamWidth, ship->info->beamWidth, 7, 2);
                    } else if (D_8012118C < 300) {
                        D_8012118C--;
                    }
                } else if ((AI_RAND() & 0x3F) == 0) {
                    Ai_FireWeaponWithSpread(ship, target, 0x13, 0x3FF, dist, 2);
                }
            } else {
                ship->flags &= ~0x1000;
            }
        }
        if (st->state == 0) {
            return;
        }
    }
    switch (st->state) {
    case 1:
        if (*ship->nodes->flags & 0x10) {
            Obj_SetNodeSpin(ship, 0, 0, 0x3FF);
            st->state++;
            ship->info->glow[0] = 4000;
            ship->info->glow[1] = 4000;
            ship->info->glow[2] = 4000;
            ship->info->glow[3] = 4000;
            ship->info->glow[4] = 4000;
            ship->info->glow[5] = 4000;
        }
        break;
    case 2:
        if (*ship->nodes->flags & 0x10) {
            st->state = 5;
            st->timer2 = 30;
            st->b1F = 1;
        }
        break;
    case 3:
        ship->flags &= ~0x200;
        if (*ship->nodes->flags & 0x10) {
            Obj_SetNodeSpin(ship, 0, 1, 0x3FF);
            st->state++;
            ship->info->glow[0] = 0;
            ship->info->glow[1] = 0;
            ship->info->glow[2] = 0;
            ship->info->glow[3] = 0;
            ship->info->glow[4] = 0;
            ship->info->glow[5] = 0;
        }
        break;
    case 4:
        if (*ship->nodes->flags & 0x10) {
            st->b1F = 0;
            st->state = st->next;
        }
        break;
    case 5:
        if (--st->timer2 == 0) {
            Carrier_CheckBaysDestroyed(ship, st);
            if (st->failed == 0) {
                st->state = st->next;
            } else {
                st->state = 3;
            }
            st->next = 0;
        }
        break;
    case 6:
        Vec3_Sub(&v, ship->pos, target->pos);
        Vec3_AddInPlace(&v, ship->pos);
        ship->flags |= 0x200;
        if (Ai_SteerTowards(ship, &v, 0, 6, 0)) {
            if (Carrier_LaunchFightersFromBays(ship)) {
                Fx_AddScreenFlash(0xD2, 0x7C, 0x36);
            } else {
                st->failed = 1;
            }
            st->state = 3;
            st->next = 0;
            ship->flags &= ~0x200;
            st->announce = 1;
            st->launches++;
        } else {
            Ai_MoveShip(ship, 0);
        }
        break;
    case 7:
        ship->flags |= 0x400;
        if (--st->timer == 0) {
            st->state = 3;
            st->next = 0;
            ship->flags &= ~0x400;
        }
        break;
    case 8:
        if (st->aimed == 0) {
            ship->flags |= 0x1200;
            Vec3_Sub(&v, ship->pos, target->pos);
            Vec3_AddInPlace(&v, ship->pos);
            if (Ai_SteerTowards(ship, &v, 0, 6, 0)) {
                st->aimed = 1;
            } else {
                goto move;
            }
        } else {
            if (st->timer++ < 360) {
                if ((st->timer & 3) == 0) {
                    st->charge++;
                }
            } else if (st->timer >= 541) {
                if (--st->charge == 0) {
                    st->state = 3;
                    st->next = 0;
                    ship->flags &= ~0x1000;
                }
            } else {
                if (st->timer == 361) {
                    Fx_AddScreenFlash(0xFF, 0xFF, 0);
                }
                Carrier_SpawnBoltSparkJets(ship);
                if (g_FrameCounter & 1) {
                    k = (g_FrameCounter & 7) >> 1;
                    if (Ship_HasHardpointAmmo(ship, 9, k)) {
                        one = 1;
                        Ship_GetNthHardpointOfType(ship, type, 9, &v, k, one);
                        sv[0] = v.vx;
                        sv[1] = v.vy;
                        sv[2] = v.vz;
                        Ship_LocalToWorldScaled(ship, &v, &v, 1);
                        k = 0xB;
                        Vec3_Sub(&d, target->pos, &v);
                        Math_NormalizeVector(&d, &d);
                        cfg = D_80116B70;
                        Math_MatrixFromDirection(&m, &d);
                        gl = D_8011C308;
                        p = Proj_FireFromShip(ship, &ship->mat, &m, cfg->projType,
                                              Obj_GetSpeed(ship) + gl->speedBonus * 4, sv, one, k);
                        if (p != NULL) {
                            Projectile_ApplyTemplate(ship, p, &m, 0xB, cfg->tmpl, cfg);
                        }
                        *(u16 *)(p + 6) <<= 2;
                        v.vx = sv[0];
                        v.vy = sv[1];
                        v.vz = sv[2];
                        Ship_ScaleByModelShift(ship, &v);
                        fx = Fx_SpawnMuzzleFlash(ship, &v, 0xAAAA, 0xFFFF);
                        *fx |= 2;
                    }
                }
            }
            ship->bars = st->charge;
        }
        break;
    case 9:
        ship->flags |= 0x200;
        Vec3_Sub(&v, ship->pos, target->pos);
        Vec3_AddInPlace(&v, ship->pos);
        if (Ai_SteerTowards(ship, &v, 0, 6, 0)) {
            st->timer = 0;
            Fx_AddScreenFlash(0xFF, 0, 0);
            st->beams[0] = Carrier_FireBayBeam(ship, type, 0);
            st->beams[1] = Carrier_FireBayBeam(ship, type, 1);
            st->beams[2] = Carrier_FireBayBeam(ship, type, 2);
            st->beams[3] = Carrier_FireBayBeam(ship, type, 3);
            st->beams[4] = NULL;
            st->state++;
        } else {
        move:
            ship->info->speed28 = 0;
            Ai_MoveShip(ship, 0);
        }
        break;
    case 10:
        d.vx = -ship->mat.m[0][2];
        d.vy = -ship->mat.m[1][2];
        d.vz = -ship->mat.m[2][2];
        d.vx <<= 4;
        d.vy <<= 4;
        d.vz <<= 4;
        Vec3_AddInPlace(&d, ship->pos);
        n = Carrier_UpdateBayBeam(ship, &st->beams[0], &d, 0, st);
        n += Carrier_UpdateBayBeam(ship, &st->beams[1], &d, 1, st);
        n += Carrier_UpdateBayBeam(ship, &st->beams[2], &d, 2, st);
        n += Carrier_UpdateBayBeam(ship, &st->beams[3], &d, 3, st);
        r = Math_RandRange(0xAA, 0xFF);
        g = Math_RandRange(0, 0x22);
        done = 0;
        if (st->timer >= 30) {
            Fx_QueueGlowDisc(&d, 2000, r | (r << 8), g | (g << 8));
            Fx_QueueGlowDisc(&d, st->timer * 32 + 2400, Math_RandRange(0x88, 0xFF), 0);
        }
        if (st->timer >= 120) {
            if (st->beams[4] == NULL) {
                st->timer2 = 0;
                Vec3_Sub(&v, &d, ship->pos);
                Ship_UnscaleByModelShift(ship, &v);
                ApplyTransposeMatrixLV(&ship->mat, &v, &v);
                Vec3_Zero(&d);
                st->beams[4] = Beam_FireAtTarget(ship, &v, target, &d, 0xF0,
                                                 ship->info->beamWidth * 4, ship->info->beamWidth * 4, 5);
                st->beams[4]->a0 = 30;
                st->beams[4]->a4 = 0;
                st->beams[4]->d4 = 0x4000;
                st->beams[4]->c8 = 0xFFFF;
            }
            if (st->timer2++ >= 120) {
                done = 1;
            }
        } else {
            st->timer++;
        }
        if (n >= 2) {
            if (done == 0) {
                break;
            }
        }
        {
            if (st->beams[0] != NULL) Beam_Kill(st->beams[0]);
            if (st->beams[1] != NULL) Beam_Kill(st->beams[1]);
            if (st->beams[2] != NULL) Beam_Kill(st->beams[2]);
            if (st->beams[3] != NULL) Beam_Kill(st->beams[3]);
            if (st->beams[4] != NULL) Beam_Kill(st->beams[4]);
            ship->flags &= ~0x200;
            st->state = 3;
            st->next = 0;
        }
        break;
    }
}
