/** Ship_UpdateAllPerViewport @ 0x8006EF74 (GAME.OVL) [confirmed]
 * Per viewport (80058dcc) scans the object list Obj_GetListHead(1) via +0x130: nearest enemy in state+0x3C,
 * nearest table 0x80058ce8 (stride 0xC), then per ship sparks/trails, damage, name label, arcs,
 * Fx_SpawnPulseRing, timer ext+0x154 (INVINCIBILITY OFF), periodic damage ext+0x16C; caller Game_Main
 */
#include "common.h"

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;

typedef struct {
    u8 pad0[0x1A];
    u8 type;
} ShipDef;

typedef struct {
    u8 pad0[0x50];
    ShipDef *def;
    u8 pad54[0x88 - 0x54];
    SVECTOR labelPos;
    u8 pad90[0x9C - 0x90];
    s32 hullEmitters;
    u8 padA0[4];
    char *label;
    s16 labelTimer;
    s16 labelWidth;
    s32 labelColor;
    s32 beamTrigger;
    u8 padB4[4];
    s16 beamTimer;
    s16 beamHold;
    u8 padBC[0xCC - 0xBC];
    s16 pulseOn;
    s16 pulseTimer;
    s16 pulsePeriod;
    s16 pulseSize;
    s32 pulseColor;
    u8 padD8[0x154 - 0xD8];
    s16 msgTimer;
    u8 pad156[0x15C - 0x156];
    s16 *fade;
    void *arcs0;
    void *arcs1;
    u8 pad168[4];
    s16 dotTimer;
    s16 dotDamage;
    s16 dotPeriod;
} ShipInfo;

typedef struct Obj {
    ShipInfo *info;
    u8 pad4[6];
    u8 visible[2];
    s8 active;
    s8 kind;
    u8 padE[6];
    s32 x, y, z;
    u8 pad20[0x3C - 0x20];
    s32 hp;
    u8 pad40[0xFC - 0x40];
    s32 flags;
    s32 flags2;
    s32 flags3;
    u8 pad108[0x130 - 0x108];
    struct Obj *next;
    u8 pad134[0x13C - 0x134];
    s32 dist;
    u8 pad140[0x154 - 0x140];
    s32 blink;
} Obj;

typedef struct {
    s32 pad0;
    Obj *obj;
    s32 x, y, z;
} Camera;

typedef struct {
    u8 pad0[0x3C];
    Obj *target;
    u8 pad40[0x92 - 0x40];
    s16 targetFriendly;
    u8 pad94[0x1C0 - 0x94];
} PlayerCtl;

typedef struct {
    u8 pad0[0xA];
    s16 kind;
    u8 padC[2];
    s16 maxHp;
    u8 pad10[0x44 - 0x10];
} ShipType;

typedef struct {
    u8 pad0[0x18];
    Obj *obj;
    u8 pad1C[0xC8 - 0x1C];
} ViewInfo;

typedef struct {
    Obj *obj;
    s32 dist;
    s32 pad;
} Entry;

typedef struct {
    s32 count;
    Entry e[3][5];
    u8 padB8[0xE8 - 0xB8];
    s16 cam;
} TargetList;

#define RAND() (g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5))

s32 Math_ApproxDistance3(s32 x, s32 y, s32 z);
Obj *Obj_GetListHead(s32 list);
void Obj_DrawBlinkLights(Obj *o);
s32 Math_RandRange(s32 a, s32 b);
void Fx_SpawnSparks(Obj *o, s32 n);
void Model_GetRandomVertex(Obj *o, VECTOR *v);
s32 Fx_UsesAltExplosionColor(Obj *o);
void Fx_AttachDamageTrail(Obj *o, VECTOR *v, s32 alt);
void Hud_DrawShipNameLabel(Obj *o);
s32 Fx_UpdateShipArcs(Obj *o, void *arcs);
void Mem_Free(void *p);
s32 Snd_PickImpactSound(void);
void Snd_PlayAtPosition(s32 *pos, s32 id);
s32 Color_StepFade(void *p);
void Hud_ShowMessage(char *msg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Tractor_UpdateShipBeamTrigger(Obj *o);
void Fx_SpawnPulseRing(s32 *pos, s32 color, s32 size, s32 n);
void Ship_UpdateHullEmitters(Obj *o);
void SetRotMatrix(MATRIX *m);
void SetTransMatrix(MATRIX *m);
void Text_SetFont(s32 f);
void Text_SetColor(s32 c);
s32 RotTransPers(SVECTOR *v, s32 *sxy, s32 *p, s32 *flag);
void Text_Draw(char *s, s32 x, s32 y);
void Ship_ApplyDamage(Obj *o, Obj *src, s32 *pos, s32 a, s32 b, s32 c, s32 d);
void Mission_OnShipDestroyed(ShipDef *d, s32 a, s32 b);
void Mission_OnShipHit(ShipDef *d, ShipDef *e, s32 b);

extern char *D_8004F850;
extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern Camera *g_CurrentCamera;
extern TargetList D_80058CE4;
extern MATRIX D_8005B400;
extern PlayerCtl D_8005BDA8[];
extern Obj *g_PlayerShips;
extern ShipType *g_ShipTypes;
extern s16 D_8011C36C;
extern ViewInfo D_8011E650[];

void Ship_UpdateAllPerViewport(void) {
    VECTOR vtx;
    s16 sxy[4];
    s32 p;
    s32 n;
    s32 i;
    s32 best;
    s32 found;
    s32 maxd;
    s32 bi;
    s32 f4;
    s32 flags;
    s32 d;
    PlayerCtl *pc;
    Obj *o;
    ShipType *t;
    ShipDef *def;
    ShipInfo *info;
    ViewInfo *vi;
    s32 cam;

    n = 0;
    pc = &D_8005BDA8[D_80058CE4.cam];
    for (i = 0; i < D_80058CE4.count; i++) {
        D_80058CE4.e[D_80058CE4.cam][i].dist = 99999999;
    }
    pc->target = NULL;
    best = 99999999;
    found = 0;
    for (o = Obj_GetListHead(1); o != NULL; o = o->next) {
        if (o->active == 0) {
            continue;
        }
        if ((o->flags & 0x80) && (o->flags & 0x08000004)) {
            d = Math_ApproxDistance3(o->x - g_CurrentCamera->x, o->y - g_CurrentCamera->y,
                                     o->z - g_CurrentCamera->z);
            *(s32 *)((u8 *)o + 0x13C) = d;
            if (o != g_CurrentCamera->obj) {
                flags = o->flags;
                if (!(flags & 0x10)) {
                    if (d < best) {
                        if (found == 0) {
                            if (pc->targetFriendly == 0) {
                                if (flags & 0x4000) {
                                    goto set;
                                }
                            } else if (!(flags & 0x4000)) {
                            set:
                                pc->target = o;
                                best = o->dist;
                            }
                        }
                    }
                }
            }
            flags = o->flags;
            if (!(flags & 0x60010) && o->info != NULL && (flags & 4) && o->active != 0x6B &&
                o->dist < 150000) {
                if (o->kind < 2) {
                    bi = -1;
                    if (n < D_80058CE4.count - 1) {
                        D_80058CE4.e[D_80058CE4.cam][n].dist = o->dist;
                        D_80058CE4.e[D_80058CE4.cam][n].obj = o;
                        n++;
                    } else {
                        maxd = 0;
                        for (i = 0; i < D_80058CE4.count - 1; i++) {
                            if (maxd < D_80058CE4.e[D_80058CE4.cam][i].dist) {
                                bi = i;
                                maxd = D_80058CE4.e[D_80058CE4.cam][i].dist;
                            }
                        }
                        if (o->dist < maxd) {
                            D_80058CE4.e[D_80058CE4.cam][bi].dist = o->dist;
                            D_80058CE4.e[D_80058CE4.cam][bi].obj = o;
                        }
                    }
                } else {
                    if (o->dist < D_80058CE4.e[D_80058CE4.cam][D_80058CE4.count - 1].dist) {
                        D_80058CE4.e[D_80058CE4.cam][D_80058CE4.count - 1].dist = o->dist;
                        D_80058CE4.e[D_80058CE4.cam][D_80058CE4.count - 1].obj = o;
                    }
                }
            }
        }
        if (o->blink != 0) {
            Obj_DrawBlinkLights(o);
        }
        if (o->kind < 2 && o != g_CurrentCamera->obj) {
            f4 = o->flags;
            if ((f4 & 0x80000090) == 0x80000080 && o->dist < 75000 && !(o->flags3 & 2) &&
                !(f4 & 0x60000)) {
                t = &g_ShipTypes[o->info->def->type];
                if (t->kind == 2 || o->visible[D_80058CE4.cam] != 0) {
                    if (o->hp < (t->maxHp * 3) >> 2) {
                        Fx_SpawnSparks(o, Math_RandRange(1, 2));
                        Model_GetRandomVertex(o, &vtx);
                        Fx_AttachDamageTrail(o, &vtx, Fx_UsesAltExplosionColor(o));
                    }
                }
            }
        }
        if (o->info == NULL) {
            continue;
        }
        if (o->flags3 & 0x40000000) {
            Hud_DrawShipNameLabel(o);
        }
        if (o->info->arcs0 != NULL && !(o->flags & 0x10)) {
            if (Fx_UpdateShipArcs(o, o->info->arcs0)) {
                Mem_Free(o->info->arcs0);
                o->info->arcs0 = NULL;
            }
            if (D_80058CE4.cam == 0 && !(g_FrameCounter & 7)) {
                Snd_PlayAtPosition(&o->x, Snd_PickImpactSound());
            }
        }
        if (o->info->arcs1 != NULL && !(o->flags & 0x10)) {
            if (Fx_UpdateShipArcs(o, o->info->arcs1)) {
                Mem_Free(o->info->arcs1);
                o->info->arcs1 = NULL;
            }
        }
        if (o->info->fade != NULL && Color_StepFade(o->info->fade)) {
            if (o->info->fade[0xB] != 0) {
                o->info->fade[0xB]--;
                if (o->info->fade[0xB] <= 0) {
                    Mem_Free(o->info->fade);
                    o->info->fade = NULL;
                }
            }
        }
        if (o->info->msgTimer != 0 && D_80058CE4.cam == 0) {
            o->info->msgTimer--;
            if (o->info->msgTimer == 0) {
                if (o->flags & 0x800000) {
                    o->flags ^= 0x800000;
                }
                if (o == g_PlayerShips) {
                    Hud_ShowMessage(D_8004F850, 0, 1, 30, 170, 1, 0);
                } else {
                    Hud_ShowMessage(D_8004F850, 0, 1, 30, 170, 1, 1);
                }
            }
        }
        if (o->info->beamTrigger != 0 && o->info->beamHold == 0 && !(o->flags & 0x10)) {
            o->info->beamTimer--;
            if (o->info->beamTimer <= 0) {
                Tractor_UpdateShipBeamTrigger(o);
                o->info->beamTimer = (RAND() & 0xF) + 30;
            }
        }
        if (o->info->pulseOn != 0) {
            o->info->pulseTimer--;
            if (o->info->pulseTimer <= 0) {
                Fx_SpawnPulseRing(&o->x, o->info->pulseColor, o->info->pulseSize, 45);
                o->info->pulseTimer = o->info->pulsePeriod;
            }
        }
        if (o->info->hullEmitters != 0 && !(o->flags & 0x10)) {
            Ship_UpdateHullEmitters(o);
        }
        cam = D_80058CE4.cam;
        info = o->info;
        vi = &D_8011E650[cam];
        if (info->label != NULL && vi->obj == o && D_8011C36C == 0) {
            if (o->visible[cam] && !(o->flags & 0x10)) {
                D_8005B400.t[0] = 0;
                D_8005B400.t[1] = 0;
                D_8005B400.t[2] = 0;
                SetRotMatrix(&D_8005B400);
                SetTransMatrix(&D_8005B400);
                Text_SetFont(0x72);
                Text_SetColor(o->info->labelColor);
                RotTransPers(&o->info->labelPos, (s32 *)sxy, &p, &p);
                Text_Draw(o->info->label, sxy[0] - (o->info->labelWidth >> 1), sxy[1] + 10);
            }
            if (o->info->labelTimer != 0) {
                o->info->labelTimer--;
                if (o->info->labelTimer <= 0) {
                    Mem_Free(o->info->label);
                    o->info->label = NULL;
                }
            }
        }
        if (o->info->dotPeriod != 0 && D_80058CE4.cam == 0) {
            o->info->dotTimer--;
            if (o->info->dotTimer == 0) {
                def = o->info->def;
                Ship_ApplyDamage(o, NULL, &o->x, 0, o->info->dotDamage, o->info->dotDamage, 2);
                if (o->hp <= 0) {
                    Mission_OnShipDestroyed(def, -1, 1);
                }
                if (o->active != 0) {
                    Mission_OnShipHit(def, def, 1);
                    o->info->dotTimer = o->info->dotPeriod;
                }
            }
        }
    }
    if (D_80058CE4.e[0][0].obj->flags2 & 0x2000) {
        D_80058CE4.e[0][1] = D_80058CE4.e[0][0];
    }
}
