#include "common.h"
/** Ai_UpdateWanderAndPulse @ 0x800AC5D8 (GAME.OVL) [confirmed]
 * Read: states obj+0x60: 0/1 wander like order 8 (random target 5000..60000, return toward the anchor beyond the
 * radius); 3 rest; 2 spins (Obj_SetNodeSpin) and emits rings (Fx_SpawnShockwaveRing) 2-4 times, sending event
 * 0x2D to the nearest non-capital enemy (Ship_FindNearestEnemy filter 1) within range.
 */

typedef struct Tail { u8 pad[0x2C]; s16 *sizes; } Tail;
typedef struct Info { u8 pad[0x20]; Tail *tail; } Info;
typedef struct Rec { Info *info; u8 pad[96]; } Rec;
typedef struct Hull { s32 pad0; s32 scale; u8 pad8[4]; s32 index; } Hull;
typedef struct Mdl { u8 pad[4]; Hull *hull; } Mdl;
typedef struct Ev { s32 id; } Ev;
struct Ai;
typedef struct Link { u8 pad[0x1C]; struct Ai *target; } Link;
typedef struct Obj {
    u8 pad00[0x28];
    s32 f28;
    u8 pad2C[0x14];
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[4];
    Ev *ev;
    Link *link;
    u8 pad58[0x70];
    s16 slot;
} Obj;
typedef struct St {
    s32 range;
    s32 pulseRange;
    s32 chance;
    s32 state;
    s32 count;
    s32 maxCount;
    s32 nodeArg;
    s32 cooldown;
} St;
typedef struct Ai {
    Obj *obj;
    u8 pad04[8];
    s8 dead;
    u8 pad0D[7];
    s32 pos[3];
    u8 pad20[0x34];
    St st;
    u8 pad74[0x44];
    s32 timer;
    u8 padBC[0x50];
    s32 matrix[1];
    u8 pad110[0x34];
    Mdl *mdl;
    u8 pad148[0x18];
    s16 id;
} Ai;
typedef struct Tmpl { u8 pad[0x10]; s32 wanderRange; u8 pad14[0x30]; } Tmpl;

extern Rec D_8005C9C4[];
extern Tmpl *D_8011C2FC;
extern struct { s32 value; } D_8011B40C;
extern struct { s32 value; } D_8011B410;

extern s32 Math_RandRange(s32 lo, s32 hi);
extern s32 Math_RandRangeSigned(s32 lo, s32 hi);
extern s32 Ship_GetDistanceInRadii(Ai *a, Ai *b);
extern s32 Ship_GetDistance(Ai *a, Ai *b);
extern Ai *Ship_FindNearestEnemy(Ai *a, s32 flag);
extern void Ai_ComputeBearing(Ai *a, s32 *pos, s32 arg);
extern s32 Ai_SteerTowards(Ai *a, s32 *pos, s32 b, s32 c, s32 d);
extern void Ai_MoveShip(Ai *a, s32 arg);
extern void Obj_SetNodeSpin(Ai *a, s32 b, s32 c, s32 d);
extern void Fx_SpawnShockwaveRing(Ai *a);
extern void Script_RaiseEvent(s32 id, s32 b, s32 c, Ev **args, s32 e);

void Ai_UpdateWanderAndPulse(Ai *ai) {
    s32 pos[3];
    s32 pad;
    Ev *ev[2];
    Tmpl *tmpl;
    Ai *other;
    Link *link;
    s32 state;
    s32 r;
    s32 big;
    s32 found;
    St *s;
    Info *info;
    Hull *hull;
    s16 *size;

    other = 0;
    s = &ai->st;
    tmpl = &D_8011C2FC[ai->obj->slot];
    link = ai->obj->link;
    if (link != 0) {
        other = link->target;
        if (other != 0) {
            if (other->dead == 0) {
                link->target = 0;
                other = 0;
            }
        }
    }
    state = s->state;
    switch (state) {
    case 0:
    case 1:
        if (--ai->timer <= 0) {
            if (s->state != 0) {
                r = Math_RandRange(1, 0xD);
                if (s->chance >= r) {
                    ai->obj->f28 = 0;
                    s->cooldown = 0x3C;
                    s->state = 3;
                    break;
                }
            }
            s->state = 1;
            found = 0;
            if (other != 0) {
                if (s->range < Ship_GetDistanceInRadii(ai, other)) {
                    Ai_ComputeBearing(ai, other->pos, 0);
                    ai->timer = Math_RandRange(0x78, 0xB4);
                    *(s32 *)((u8 *)ai->obj + 0x40) = D_8011B40C.value;
                    *(s32 *)((u8 *)ai->obj + 0x44) = D_8011B410.value;
                    found = 1;
                }
            }
            if (found == 0) {
                pos[0] = ai->pos[0] + Math_RandRangeSigned(0x1388, 0xEA60);
                pos[1] = ai->pos[1] + Math_RandRangeSigned(0x1388, 0xEA60);
                pos[2] = ai->pos[2] + Math_RandRangeSigned(0x1388, 0xEA60);
                Ai_SteerTowards(ai, pos, 0, 0, 0);
                ai->timer = Math_RandRange(0x3C, 0xD2);
                *(s32 *)((u8 *)ai->obj + 0x48) = D_8011B40C.value;
                *(s32 *)((u8 *)ai->obj + 0x44) = D_8011B410.value;
            }
            r = tmpl->wanderRange;
            ai->obj->f28 = Math_RandRange(r >> 2, r);
        }
        break;
    case 3:
        if (--s->cooldown <= 0) {
            s->state = 2;
            s->maxCount = Math_RandRange(2, 4);
            s->count = 0;
            s->cooldown = 0;
            Obj_SetNodeSpin(ai, 0, 3, s->nodeArg);
        }
        break;
    case 2:
        if (s->cooldown != 0) {
            s->cooldown--;
            break;
        }
        info = D_8005C9C4[ai->id].info;
        hull = ai->mdl->hull;
        size = info->tail->sizes + hull->index * 4;
        big = ((hull->scale * *size) >> 16) >= 0x5A;
        if (big) {
            s->cooldown = 0x1E;
            Fx_SpawnShockwaveRing(ai);
            s->count++;
            if (s->count >= s->maxCount) {
                Obj_SetNodeSpin(ai, 0, 1, s->nodeArg);
                s->state = 0;
            }
            other = Ship_FindNearestEnemy(ai, 1);
            if (other != 0 && other->obj != 0 && other->obj->ev != 0) {
                if (Ship_GetDistance(ai, other) <= s->pulseRange) {
                    ev[0] = other->obj->ev;
                    ev[1] = ai->obj->ev;
                    Script_RaiseEvent(other->obj->ev->id, 0xFF, 0x2D, ev, state);
                }
            }
        }
        break;
    }
    if (s->range != 0) {
        Ai_MoveShip(ai, 0);
    }
}
