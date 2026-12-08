#include "common.h"
/** Fx_AttachDamageTrail @ 0x8010B760 (GAME.OVL) [confirmed]
 * Param (obj, local int* offset or NULL, color index). Actual callers: Player_Update (0x8006F478, when health is
 * below 3/4 of max, together with Fx_SpawnSparks and Model_GetRandomVertex) and Ship_OnFighterDestroyed
 * (0x8010DB48 and 0x8010DC90); the previous note cited Obj_CloneShip, not verified. Uses Fx_AllocDebrisSlot:
 * copies object position (obj+0x14, 4 words) to +0x28, trail color +0x24 = 0x8011A064[idx] (or 0x8011A070[idx]
 * if obj+0x3C != 0), no model (+0x1C = 0), local offset in +0x104 (shifted per obj+0xD), object in +0x100, mode
 * +2 = 0, group Fx_AcquireSortGroup(obj), life 0x10, and sets bit 2 of obj+0x104. Fx_UpdateDebris keeps life at
 * 0x10 while obj+0xFC < 0, otherwise the trail runs out.
 */

typedef struct V4 { s32 x, y, z, w; } V4;
typedef struct Obj {
    u8 pad0[0xD];
    s8 shift;
    u8 padE[6];
    V4 pos;
    u8 pad24[0x18];
    s32 f3C;
    u8 pad40[0xC4];
    s32 flags;
} Obj;

typedef struct Debris {
    s16 kind;
    s16 f2;
    u8 pad4[0x18];
    s16 f1C;
    u8 pad1E[6];
    s32 f24;
    V4 pos;
    u8 pad38[0xC0];
    s32 sortGroup;
    s16 fFC;
    s16 fFE;
    Obj *owner;
    s32 vx;
    s32 vy;
    s32 vz;
} Debris;

s32 Fx_AcquireSortGroup(void *);
Debris *Fx_AllocDebrisSlot();
extern s32 D_8011A064[];
extern s32 D_8011A070[];

Debris *Fx_AttachDamageTrail(Obj *obj, s32 *vel, s32 idx) {
    Debris *d;

    d = Fx_AllocDebrisSlot();
    d->pos = obj->pos;
    if (obj->f3C != 0) {
        d->f24 = D_8011A070[idx];
    } else {
        d->f24 = D_8011A064[idx];
    }
    d->f1C = 0;
    d->fFC = 0;
    if (vel != 0) {
        if (obj->shift > 0) {
            d->vx = vel[0] << obj->shift;
            d->vy = vel[1] << obj->shift;
            d->vz = vel[2] << obj->shift;
        } else {
            d->vx = vel[0] >> -obj->shift;
            d->vy = vel[1] >> -obj->shift;
            d->vz = vel[2] >> -obj->shift;
        }
    } else {
        d->vx = 0;
        d->vy = 0;
        d->vz = 0;
    }
    d->owner = obj;
    d->f2 = 0;
    d->fFE = 0;
    d->sortGroup = Fx_AcquireSortGroup(obj);
    d->kind = 0x10;
    obj->flags |= 2;
    return d;
}
