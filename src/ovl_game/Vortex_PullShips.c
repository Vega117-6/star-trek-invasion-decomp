#include "common.h"
/** Vortex_PullShips @ 0x800FC7EC (GAME.OVL) [confirmed]
 * Ship_CollectInRange radius 50000 (unless 8011C36C != 0): for each non-owner ship (+0x78) without
 * +0x100&0x200000 nor +0x104&0x40000 (SetVortexImmune) applies Vortex_ApplyPull with shift size+5 and alters the
 * angles +0xE/+0x10/+0x12; returns 1 if a ship is within the radius of table 0x8005C9DA[+0x160*0x32] scaled by
 * +0xD; called from states 1 and 2 of 800FDB4C.
 */

int abs(int);
#define ABS(x) abs(x)
typedef struct Obj {
    u8 pad0[0xD];
    s8 sizeShift;
    u16 velX;
    u16 velY;
    u16 velZ;
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0x100 - 0x20];
    u32 flags0;
    u32 flags1;
    u8 pad108[0x160 - 0x108];
    s16 typeIdx;
} Obj;

typedef struct Vortex {
    u8 pad0[0x14];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0x78 - 0x20];
    Obj *owner;
} Vortex;

s32 Obj_GetSizeClass(Obj *);
s32 Ship_CollectInRange(Vortex *, s32, Obj **, s32);
void Vortex_ApplyPull(void *, void *, Vortex *, s32);
extern Obj *D_80059AD8[];
typedef struct Lim { s16 v; u8 pad[98]; } Lim;
extern Lim D_8005C9DA[];
extern s16 D_8011C36C;

s32 Vortex_PullShips(Vortex *v) {
    s32 hit = 0;
    s32 count;
    Obj **list;
    Obj *o;
    Obj *p;
    Obj *q;
    s8 sh;
    s32 vx;
    s32 size;
    s32 lim;
    s32 d;
    s32 mask;
    s32 qy, vy, qz, vz;
    if (D_8011C36C != 0) {
        return 0;
    }
    count = Ship_CollectInRange(v, 0xC350, D_80059AD8, 0);
    list = D_80059AD8;
    if (count > 0) {
        mask = 0xFF;
        do {
            size = Obj_GetSizeClass(*list);
            o = *list;
            if (o != v->owner && !(o->flags0 & 0x200000) && !(o->flags1 & 0x40000)) {
                Vortex_ApplyPull(&o->posX, (u8 *)o + 0x2C, v, size + 5);
                o = *list;
                if ((s32)o & 0x20) {
                    o->velX = o->velX + (((s32)o >> 16) & (mask >> size));
                } else {
                    o->velX = o->velX - (((s32)o >> 16) & (mask >> size));
                }
                o = *list;
                if ((s32)o & 0x80) {
                    o->velY = o->velY + (((s32)o >> 20) & (mask >> size));
                } else {
                    o->velY = o->velY - (((s32)o >> 20) & (mask >> size));
                }
                o = *list;
                if ((s32)o & 0x100) {
                    o->velZ = o->velZ + (((s32)o >> 22) & (mask >> size));
                } else {
                    o->velZ = o->velZ - (((s32)o >> 22) & (mask >> size));
                }
                p = *list;
                sh = p->sizeShift;
                lim = D_8005C9DA[p->typeIdx].v;
                if (sh > 0) {
                    lim = lim << sh;
                } else {
                    lim = lim >> -sh;
                }
                q = *list;
                vx = v->posX;
                if (ABS(q->posX - vx) < lim) {
                    if (ABS(q->posY - v->posY) < lim) {
                        if (ABS(q->posZ - v->posZ) < lim) {
                            hit = 1;
                        }
                    }
                }
            }
            count--;
            list++;
        } while (count > 0);
    }
    return hit;
}
