#include "common.h"
/** Tractor_CreateDamageLink @ 0x800E3238 (GAME.OVL) [confirmed]
 * Only caller Carrier_Update: Obj_Create with +0x48 Tractor_UpdateDamageLink and +0x4c Tractor_DestroyLink, ship
 * +0x54, target +0x68 (+0xfc|=0x1000, +0x100|=1), damage +0x70, increment +0x7c, interval +0x74, absorbable
 * projectiles +0x84, 0x98 bytes of strips with Tractor_InitBeamStrip; and a beam that damages, not the player's
 * tractor.
 */

typedef struct Beam {
    u8 pad0[0x10];
    s32 id;
    s32 pos[3];
    u8 pad20[0x5C];
    u16 cur;
    u16 max;
} Beam;

typedef struct Link {
    void *owner;
    s32 vec[3];
    s32 padv;
    s32 target;
    Beam *beam;
    s32 arg3;
    s32 arg5;
    s32 one;
    s32 arg4;
    s32 zero2;
    s32 arg6;
    s32 rel[3];
    s32 pad;
    s32 zero;
} Link;

typedef struct Obj {
    u8 pad0[0x48];
    void *update;
    void *destroy;
    u8 pad50[4];
    Link link;
} Obj;

typedef struct Ent {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad20[0xDC];
    u32 flags;
    u32 flags2;
} Ent;

typedef struct Own {
    u8 pad0[0x14];
    s32 pos[3];
    u8 pad20[0xEC];
    u8 mtx[1];
} Own;

extern void ApplyMatrixLV(void *, void *, s32 *);
extern void ApplyTransposeMatrixLV(void *, void *, void *);
extern s32 Math_ApproxDistance3(s32, s32, s32);
extern void *Mem_Alloc(s32);
extern Obj *Obj_Create(s32, s32, s32, s32, s32);
extern void Tractor_InitBeamStrip(void *, void *, void *, s32);
extern s32 D_8005BEE4;
extern s32 D_8005C0A4;
extern s32 D_8011AB94;
extern void Tractor_DestroyLink();
extern void Tractor_UpdateDamageLink();

void Tractor_CreateDamageLink(Own *owner, void *mat, Ent *target, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Obj *o;
    Link *l;
    s32 v[3];

    o = Obj_Create(0, 0, 0, 0, 1);
    o->update = Tractor_UpdateDamageLink;
    o->destroy = Tractor_DestroyLink;
    o->link.owner = owner;
    o->link.target = (s32)target;
    o->link.arg3 = arg3;
    o->link.one = 1;
    o->link.zero2 = 0;
    o->link.zero = 0;
    o->link.arg5 = arg5;
    o->link.arg4 = arg4;
    o->link.arg6 = arg6;
    l = &o->link;
    target->flags |= 0x1000;
    target->flags2 |= 1;
    if (mat != 0) {
        ApplyTransposeMatrixLV(owner->mtx, mat, l->vec);
    } else {
        l->vec[2] = 0;
        l->vec[1] = 0;
        l->vec[0] = 0;
    }
    l->beam = Mem_Alloc(0x98);
    ApplyMatrixLV(owner->mtx, l->vec, v);
    v[0] += owner->pos[0];
    v[1] += owner->pos[1];
    v[2] += owner->pos[2];
    Tractor_InitBeamStrip(owner, target, l->beam,
        Math_ApproxDistance3(v[0] - ((Ent *)l->target)->pos[0], v[1] - ((Ent *)l->target)->pos[1], v[2] - ((Ent *)l->target)->pos[2]));
    l->beam->cur = l->beam->max;
    if (target->flags & 0x20000) {
        D_8005BEE4 = l->beam->id;
    } else if (target->flags & 0x40000) {
        D_8005C0A4 = l->beam->id;
    }
    l->rel[0] = target->pos[0] - owner->pos[0];
    l->rel[1] = target->pos[1] - owner->pos[1];
    l->rel[2] = target->pos[2] - owner->pos[2];
    ApplyTransposeMatrixLV(owner->mtx, l->rel, l->rel);
    D_8011AB94 = 1;
}
