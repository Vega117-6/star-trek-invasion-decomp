/** Boss_Update @ 0x800FE778 (GAME.OVL) [confirmed]
 * Per-frame callback in obj+0x48: state machine 0-0xD on obj+0x9A (wait, part selection, rays, parasites, fall),
 * sinusoidal sway on pos and Ai_FinishOrder if player 80115ED4 is null; energy net at the end.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct ShipType {
    u8 pad0[0x44];
} ShipType;

typedef struct ShipExt {
    u8 pad0[0xC8];
    s16 typeIndex;      /* 0xC8 */
} ShipExt;

typedef struct Beam {
    u8 pad0[0xA4];
    s32 fA4;
} Beam;

typedef struct BossAux {
    u8 pad0[4];
    s32 velX;           /* 0x04 */
    s32 velY;           /* 0x08 */
    s32 velZ;           /* 0x0C */
    u8 pad10[4];
    u8 active;          /* 0x14 */
    u8 netFlag;         /* 0x15 */
    u8 pad16[2];
    Beam *beamA;        /* 0x18 */
    Beam *beamB;        /* 0x1C */
    Beam *beamC;        /* 0x20 */
    u16 netTimer;       /* 0x24 */
    u16 nearTimer;      /* 0x26 */
    s32 f28;            /* 0x28 */
} BossAux;

typedef struct Boss {
    u8 pad0[0x22];
    u8 spinCount;       /* 0x22 */
    u8 pad23[3];
    s16 spin;           /* 0x26 */
    u8 pad28[0xC];
    Beam *beam;         /* 0x34 */
    u16 timer;          /* 0x38 */
    u8 level;           /* 0x3A */
    u8 mask;            /* 0x3B */
    u8 pad3C[6];
    s8 waves;           /* 0x42 */
    u8 f43;             /* 0x43 */
    u8 f44;             /* 0x44 */
    u8 f45;             /* 0x45 */
    u8 state;           /* 0x46 */
    u8 pad47;
    BossAux *aux;       /* 0x48 */
} Boss;

typedef struct Ship {
    ShipExt *ext;       /* 0x00 */
    u8 pad4[0x10];
    VECTOR pos;         /* 0x14 */
    u8 pad24[0x30];
    Boss boss;          /* 0x54 */
    u8 pad[0xF8 - 0x54 - sizeof(Boss)];
    s32 radius;         /* 0xF8 */
    u32 flagsFC;        /* 0xFC */
    u32 flags100;       /* 0x100 */
    u32 flags104;       /* 0x104 */
    u8 pad108[0x4];
    MATRIX rot;         /* 0x10C */
} Ship;

typedef struct Attach {
    u32 flags;
} Attach;

typedef struct PlayerEntry {
    u8 pad00[0xF4];
    s16 f4;
    u8 padF6[0x108 - 0xF6];
    s16 f108;
    u8 pad10A[0x1C0 - 0x10A];
} PlayerEntry;

typedef struct NetState {
    s32 pad[5];
} NetState;

extern s32 g_RandomSeed;
extern s16 D_80058DCC;
extern PlayerEntry D_8005BDA8[];
extern Ship *g_PlayerShips[2];
extern ShipType *g_ShipTypes;
extern u8 D_8011FC98;
extern u8 *D_8011FC9C;
extern u8 D_8011FCCC;
extern NetState D_8011FCD0[];

void Ai_FinishOrder(Ship *ship);
s32 rsin(s32 a);
s32 Ai_UpdateFaceTargetManeuver(Ship *ship, Ship *target, Boss *m);
Attach *Ship_FindAttachedByModel(Ship *ship, s32 model);
s32 Ship_GetDistance(Ship *a, Ship *b);
void Boss_FireEnergyNet(Ship *ship, Boss *boss, NetState *st, s32 dist);
void *Mem_Alloc(s32 size);
void Ai_InitFaceTargetManeuver(Ship *ship, Ship *target, Boss *m, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Fx_InitEnergyNetMesh(void);
void memset_80042F00(void *p, s32 v, s32 n);
void Obj_SetNodeSpin(Ship *ship, s32 a, s32 b, s32 c);
void Vec3_Sub(VECTOR *out, VECTOR *a, VECTOR *b);
void Math_NormalizeVector(VECTOR *in, VECTOR *out);
s32 Math_DotProduct(VECTOR *a, VECTOR *b);
s32 Boss_SelectActiveParts(Ship *ship, Boss *boss);
s32 Ship_GetNthHardpointOfType(Ship *ship, ShipType *type, s32 kind, VECTOR *out, s32 a, s32 b);
void Vec3_Zero(VECTOR *v);
Beam *Boss_CreateBeam(Ship *ship, VECTOR *from, Ship *target, VECTOR *offs);
s32 Boss_UpdateBeamFlicker(Boss *boss, Beam *beam, s32 a, s32 b);
void Boss_PruneDeadParts(Ship *ship, Boss *boss);
void Boss_GetEmitterPositions(Ship *ship, ShipType *type, VECTOR *out);
void Boss_DrawPartArc(Ship *ship, VECTOR *pts, s32 a, s32 b, s32 color);
void VectorNormal(VECTOR *in, VECTOR *out);
void Fx_SpawnSparkJet(VECTOR *pos, VECTOR *dir, s32 a, s32 b, s32 c, s32 d, s32 e);
void Boss_LaunchParasites(Ship *ship, Boss *boss, VECTOR *pts);
void Boss_StartPartTumble(Ship *ship, Boss *boss);
void Vec3_AddInPlace(VECTOR *a, VECTOR *b);
void Vec3_SubInPlace(VECTOR *a, VECTOR *b);
s32 Math_ApproxDistance3(s32 dx, s32 dy, s32 dz);
void Fx_AnimateEnergyNet(void);
void Boss_UpdateEnergyNet(Ship *ship, Boss *boss, NetState *st);

#define AI_RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))
#define FLD(t, p, o) (*(t *)((u8 *)(p) + (o)))

void Boss_Update(Ship *ship) {
    VECTOR a;
    VECTOR b;
    VECTOR emit[6];
    ShipType *type;
    Ship *player;
    Boss *boss;
    Boss *man;
    s32 attached;
    s32 faced;
    s32 dist;
    s32 r;
    s32 far;
    VECTOR *p;
    PlayerEntry *e;
    Ship *pl;
    NetState *net;

    faced = 0;
    boss = &ship->boss;
    man = boss;
    type = &g_ShipTypes[ship->ext->typeIndex];
    player = g_PlayerShips[0];
    net = D_8011FCD0;
    if (player == NULL) {
        Ai_FinishOrder(ship);
        return;
    }
    if (!(AI_RAND() & 1)) {
        ship->pos.vx += rsin((++FLD(u16, ship, 0x90) & 0x1F) << 7) >> 6;
    }
    if (!(AI_RAND() & 1)) {
        ship->pos.vy += rsin((++FLD(u16, ship, 0x92) & 0x1F) << 7) >> 6;
    }
    if (!(AI_RAND() & 1)) {
        ship->pos.vz += rsin((++FLD(u16, ship, 0x94) & 0x1F) << 7) >> 6;
    }
    if (FLD(u8, ship, 0x9A) != 0 && FLD(u8, ship, 0x98) == 0) {
        faced = Ai_UpdateFaceTargetManeuver(ship, player, boss);
    }
    attached = (s32)Ship_FindAttachedByModel(ship, 1);
    if (D_8011FCCC == 0) {
        boss->aux->netTimer++;
    }
    dist = Ship_GetDistance(ship, g_PlayerShips[0]);
    e = &D_8005BDA8[D_80058DCC];
    if ((g_PlayerShips[0]->flags104 & 0x10000) || e->f4 || e->f108) {
        goto near;
    }
    if (dist < 0x61A9) {
    near:
        boss->aux->nearTimer++;
    } else {
        boss->aux->nearTimer = 0;
    }
    if (boss->f44 == 0 && boss->aux->nearTimer >= 90 && D_8011FC9C != NULL && D_8011FCCC == 0
        && !(AI_RAND() & 0x7F)) {
        Boss_FireEnergyNet(ship, boss, net, dist);
    }

    switch (boss->state) {
    case 0:
        if (D_8011FC9C == NULL) {
            D_8011FC9C = Mem_Alloc(0x9B8);
        }
        Ai_InitFaceTargetManeuver(ship, player, man, 0x100, 8, 1, 0x7FF, 0, 1);
        boss->waves = 0;
        Fx_InitEnergyNetMesh();
        memset_80042F00(D_8011FC9C + 0x740, 0, 0x40);
        memset_80042F00(D_8011FC9C + 0x700, 0, 0x40);
        memset_80042F00(D_8011FC9C + 0x400, 0, 0x180);
        memset_80042F00(D_8011FC9C + 0x580, 0, 0x180);
        boss->aux->netTimer = 0;
        boss->aux->f28 = 0;
        D_8011FCCC = 0;
        boss->aux->nearTimer = 0;
        boss->state++;
        break;
    case 1:
        if (attached != 0 && !(((Attach *)attached)->flags & 0x10)) {
            break;
        }
        if (D_8011FCCC == 0) {
            if (boss->aux->netTimer >= 750) {
                if (dist <= 120000) {
                    Boss_FireEnergyNet(ship, boss, net, dist);
                }
            }
        }
        if (faced != 0) {
            if (D_8011FC98 != 0) {
                if (dist > 49999) {
                    Obj_SetNodeSpin(ship, 1, 0, 0x3FF);
                    boss->state = 13;
                    break;
                }
            }
            if (dist > 149999) {
                b.vx = ship->rot.m[0][2];
                b.vy = ship->rot.m[1][2];
                b.vz = ship->rot.m[2][2];
                Vec3_Sub(&a, &g_PlayerShips[0]->pos, &ship->pos);
                Math_NormalizeVector(&a, &a);
                if (Math_DotProduct(&b, &a) < 0xDAC) {
                    break;
                }
                boss->timer = 4;
                boss->f43 = 15;
                Obj_SetNodeSpin(ship, 1, 0, 0x3FF);
                boss->state = 12;
                break;
            }
            if (!(AI_RAND() & 3) && D_8011FC98 == 0) {
                Boss_StartPartTumble(ship, boss);
                break;
            }
            man->spin = 0;
            boss->level = 0;
            if (boss->f45 == 0 || boss->waves < boss->f45) {
                if (boss->aux->active != 0 && Boss_SelectActiveParts(ship, boss)) {
                    break;
                }
            }
            Obj_SetNodeSpin(ship, 0, 0, 0x3FF);
            boss->state++;
        } else if (boss->f44 != 0 && !Boss_SelectActiveParts(ship, boss)) {
            Ai_FinishOrder(ship);
        }
        break;
    case 2:
        man->spin += boss->level;
        if (man->spin >= 450) {
            if (boss->level != 0) {
                if (!(AI_RAND() & 1)) {
                    boss->level--;
                }
            } else {
                boss->state++;
            }
        } else if (boss->level < 10 && !(AI_RAND() & 1)) {
            boss->level++;
        }
        break;
    case 3:
        if (!(AI_RAND() & 0xF)) {
            boss->state++;
        }
        break;
    case 4:
        Ship_GetNthHardpointOfType(ship, type, 3, &a, 0, 0);
        boss->aux->beamA = NULL;
        boss->aux->beamB = NULL;
        boss->aux->beamC = NULL;
        boss->timer = 0;
        Vec3_Zero(&b);
        boss->beam = Boss_CreateBeam(ship, &a, player, &b);
        boss->aux->netFlag = D_8011FC98;
        boss->state++;
        break;
    case 5:
        boss->timer++;
        if (boss->aux->netFlag == 0) {
            boss->beam->fA4 = 0;
            if (Boss_UpdateBeamFlicker(boss, boss->beam, 30, 60)) {
                Obj_SetNodeSpin(ship, 0, 1, 0x3FF);
                boss->beam = NULL;
                boss->state++;
            }
            break;
        }
        r = g_PlayerShips[0]->radius << 1;
        if (Boss_UpdateBeamFlicker(boss, boss->beam, 15, 0x87)) {
            boss->beam = NULL;
        }
        if (boss->timer == 15) {
            Ship_GetNthHardpointOfType(ship, type, 3, &a, 0, 0);
            b.vx = 0;
            b.vy = -r;
            b.vz = 0;
            boss->aux->beamA = Boss_CreateBeam(ship, &a, player, &b);
        }
        if (boss->timer == 30) {
            Ship_GetNthHardpointOfType(ship, type, 3, &a, 0, 0);
            b.vx = -r;
            b.vy = 0;
            b.vz = r;
            boss->aux->beamB = Boss_CreateBeam(ship, &a, player, &b);
        }
        if (boss->timer == 45) {
            Ship_GetNthHardpointOfType(ship, type, 3, &a, 0, 0);
            b.vx = r;
            b.vy = 0;
            b.vz = r;
            boss->aux->beamC = Boss_CreateBeam(ship, &a, player, &b);
        }
        if (Boss_UpdateBeamFlicker(boss, boss->aux->beamA, 30, 90)) {
            boss->aux->beamA = NULL;
        }
        if (Boss_UpdateBeamFlicker(boss, boss->aux->beamB, 45, 105)) {
            boss->aux->beamB = NULL;
        }
        if (Boss_UpdateBeamFlicker(boss, boss->aux->beamC, 60, 120)) {
            boss->aux->beamC = NULL;
        }
        if (boss->timer >= 90 && boss->beam == NULL && boss->aux->beamA == NULL && boss->aux->beamB == NULL
            && boss->aux->beamC == NULL) {
            Obj_SetNodeSpin(ship, 0, 1, 0x3FF);
            boss->state++;
        }
        break;
    case 6:
        Boss_PruneDeadParts(ship, boss);
        man->spin -= boss->level;
        if (man->spin < 51) {
            if (boss->level > 1) {
                boss->level--;
            }
        } else if (boss->level < 10 && !(AI_RAND() & 1)) {
            boss->level++;
        }
        if (man->spin <= 0) {
            man->spin = 0;
            man->spinCount = 1;
            boss->state = 1;
        }
        break;
    case 7:
        Boss_PruneDeadParts(ship, boss);
        man->spin -= boss->level;
        if (man->spin < -0x351) {
            if (boss->level != 0) {
                if (AI_RAND() & 1) {
                    boss->level--;
                }
            } else {
                boss->state++;
            }
        } else if (boss->level < 10 && !(AI_RAND() & 1)) {
            boss->level++;
        }
        break;
    case 8:
        Boss_PruneDeadParts(ship, boss);
        boss->timer++;
        man->spinCount = 2;
        Boss_GetEmitterPositions(ship, type, emit);
        Boss_DrawPartArc(ship, emit, 0, 1, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 2, 3, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 4, 5, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 0, 3, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 1, 2, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 1, 4, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 0, 5, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 0, 4, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 1, 5, 0xBB3388);
        Boss_DrawPartArc(ship, emit, 3, 4, 0xBB3388);
        if (boss->timer < 90) {
            break;
        }
        for (attached = 0; (u16)attached < 6; attached++) {
            if (((boss->mask >> (u16)attached) & 1) && !(AI_RAND() & 0xF)) {
                p = &emit[(u16)attached];
                Vec3_Sub(&a, p, &ship->pos);
                VectorNormal(&a, &a);
                Fx_SpawnSparkJet(p, &a, 16, 0x100, AI_RAND() & 0x7FFF, 30, 0x100);
            }
        }
        if (boss->timer < 180) {
            break;
        }
        Boss_LaunchParasites(ship, boss, emit);
        boss->timer = 0;
        boss->waves++;
        boss->state++;
        break;
    case 9:
        boss->aux->active = 0;
        if (boss->f44 != 0) {
            Ai_FinishOrder(ship);
        }
        man->spinCount = 2;
        Boss_GetEmitterPositions(ship, type, emit);
        if (boss->timer++ >= 120) {
            boss->state++;
        }
        break;
    case 10:
        man->spinCount = 2;
        man->spin += boss->level;
        if (man->spin >= -50) {
            if (boss->level > 1) {
                boss->level--;
            }
        } else if (boss->level < 10 && !(AI_RAND() & 1)) {
            boss->level++;
        }
        if (man->spin > 0) {
            man->spinCount = 1;
            man->spin = 0;
            if (D_8011FC98 == 0) {
                Boss_StartPartTumble(ship, boss);
            } else {
                boss->state = 1;
            }
        }
        break;
    case 11:
        if (attached != 0 && !(((Attach *)attached)->flags & 0x10)) {
            break;
        }
        if (boss->timer == 0) {
            Obj_SetNodeSpin(ship, 1, 1, 0x3FF);
            boss->state = 1;
            break;
        }
        ship->pos.vx += boss->aux->velX << 1;
        ship->pos.vy += boss->aux->velY << 1;
        ship->pos.vz += boss->aux->velZ << 1;
        boss->timer--;
        break;
    case 12:
        if (attached != 0 && !(((Attach *)attached)->flags & 0x10)) {
            break;
        }
        if (boss->f43 != 0) {
            boss->f43--;
        }
        a.vx = ship->rot.m[0][2];
        a.vy = ship->rot.m[1][2];
        a.vz = ship->rot.m[2][2];
        far = dist > 85000;
        if (far) {
            a.vx += (AI_RAND() & 0x1FF) - 0x100;
            a.vy += (AI_RAND() & 0x1FF) - 0x100;
            a.vz += (AI_RAND() & 0x1FF) - 0x100;
        }
        a.vx <<= 2;
        a.vy <<= 2;
        a.vz <<= 2;
        if (!far || boss->f43 == 0) {
            if (boss->timer == 0) {
                Obj_SetNodeSpin(ship, 1, 1, 0x3FF);
                boss->state = 1;
            } else {
                boss->timer--;
            }
            a.vx = (a.vx * boss->timer) >> 2;
            a.vy = (a.vy * boss->timer) >> 2;
            a.vz = (a.vz * boss->timer) >> 2;
        }
        ship->pos.vx += a.vx;
        ship->pos.vy += a.vy;
        ship->pos.vz += a.vz;
        break;
    case 13:
        if (attached != 0 && !(((Attach *)attached)->flags & 0x10)) {
            break;
        }
        if (boss->f43 != 0) {
            boss->f43--;
        }
        pl = g_PlayerShips[0];
        b.vx = pl->rot.m[0][2] << 2;
        b.vy = pl->rot.m[1][2] << 2;
        b.vz = pl->rot.m[2][2] << 2;
        Vec3_AddInPlace(&b, &pl->pos);
        a = b;
        Vec3_SubInPlace(&b, &ship->pos);
        b.vx >>= 2;
        b.vy >>= 2;
        b.vz >>= 2;
        ship->pos.vx += b.vx;
        ship->pos.vy += b.vy;
        ship->pos.vz += b.vz;
        if (Math_ApproxDistance3(ship->pos.vx - a.vx, ship->pos.vy - a.vy, ship->pos.vz - a.vz) < 20001) {
            Obj_SetNodeSpin(ship, 1, 1, 0x3FF);
            boss->state = 1;
        }
        break;
    }
    if (D_8011FCCC != 0) {
        Fx_AnimateEnergyNet();
        Boss_UpdateEnergyNet(ship, boss, net);
    }
}
