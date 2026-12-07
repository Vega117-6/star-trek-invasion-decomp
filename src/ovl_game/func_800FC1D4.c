/** Weapon_AcquireNearestTarget @ 0x800FC1D4 (GAME.OVL) [confirmed]
 * Read: zeroes the target +0x74 and searches for the nearest (Manhattan) among objects with
 * +0xFC&0x8010010==0x8010000, (+0x100&0x2000 or ship type category 0 or 0xD), different owner, without
 * +0xFC&0x800000; then guidance state +0x7A=0x14; callers Proj_UpdateClass9 and
 * Collision_ProjectilesVsShip/Part.
 */
#include "common.h"

typedef struct ShipType {
    u8 pad0[0xA];
    s16 kind;
    u8 pad0C[0x38];
} ShipType;

typedef struct Owner {
    u8 pad0[0x50];
    s32 id;
    u8 pad54[0x74];
    s16 type;
} Owner;

typedef struct Ent {
    Owner *owner;
    u8 pad4[8];
    s8 active;
    u8 padD[7];
    s32 pos[3];
    u8 pad20[0xDC];
    u32 flags;
    u32 flags2;
    u8 pad104[0x2C];
    struct Ent *next;
} Ent;

typedef struct Lock {
    Ent *target;
    u8 pad4[2];
    s8 b6;
    s8 b7;
    u16 w8;
} Lock;

typedef struct Weapon {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s32 id;
    u8 pad10[0xC];
    s16 d0;
    u8 pad1E[4];
    s16 d1;
    u8 pad24[4];
    s16 d2;
    u8 pad2A[2];
    s32 pos[3];
    u8 pad38[0xC];
    s32 vel[3];
    u8 pad50[0x24];
    Lock lock;
} Weapon;

extern void Proj_UnregisterIncoming(Weapon *);
extern void Proj_RegisterIncoming(Weapon *);
extern Ent *Obj_GetListHead(s32);
extern ShipType *D_8011C2FC;

void Weapon_AcquireNearestTarget(Weapon *w) {
    Ent *e;
    Ent *fallback;
    s32 best;
    s32 dx, dy, dz, dist;
    s32 ex, ez, wx, wy, wz;
    s16 kind;
    Owner *own;
    Lock *lk;

    Proj_UnregisterIncoming(w);
    fallback = 0;
    best = 0;
    w->lock.target = 0;
    w->flags |= 0x40;
    e = Obj_GetListHead(1);
    lk = &w->lock;
    for (; e != 0; e = e->next) {
        if (e->active != 0 && (e->flags & 0x08010010) == 0x08010000
            && ((e->flags2 & 0x2000)
                || (e->owner != 0 && ((kind = D_8011C2FC[e->owner->type].kind) == 0 || kind == 0xD)))) {
            own = e->owner;
            if (own != 0 && w->id != own->id) {
                dist = __builtin_abs(e->pos[0] - w->pos[0]) + __builtin_abs(e->pos[1] - w->pos[1]) + __builtin_abs(e->pos[2] - w->pos[2]);
                if (e->flags & 0x800000) {
                    fallback = e;
                } else if (dist < best || lk->target == 0) {
                    lk->target = e;
                    best = dist;
                }
            }
        }
    }
    if (lk->target == 0) {
        lk->target = fallback;
    }
    Proj_RegisterIncoming(w);
    lk->b7 = 0;
    lk->b6 = 0x14;
    if (lk->target == 0) {
        w->vel[0] = (w->d0 * lk->w8) >> 12;
        w->vel[1] = (w->d1 * lk->w8) >> 12;
        w->vel[2] = (w->d2 * lk->w8) >> 12;
    }
}
