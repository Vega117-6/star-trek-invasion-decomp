/** Proj_Alloc @ 0x80071FDC (GAME.OVL) [confirmed]
 * Pops from the free list g8011a1e8, init from weapon record g8011c308+type*0x34 (u16 +2 into +0x50, u16 +0 into
 * +0x52), +1=type, +0/+2=class, +4=2000 and flag +8=1, pushed to g8011a1e4 (peak g8011a1d8) and to the head of
 * class list g8011a49c[class] (prev +0x5c, next +0x60), +0xc=param_1 and +0x10/+0x14 owner (ship +0x1c, short
 * +0x164), callback +0x54=Proj_DefaultImpact; calls WeaponType_OnProjectileSpawn(type).
 */
#include "common.h"

typedef struct Proj {
    u8 list;
    u8 type;
    u8 list2;
    u8 pad3;
    s16 life;
    s16 pad6;
    s16 active;
    s16 padA;
    u8 *owner;
    u8 *ship;
    s32 shipIdx;
    u8 pad18[0x38];
    u16 f50;
    u16 f52;
    void (*impact)(void);
    s32 f58;
    struct Proj *listPrev;
    struct Proj *listNext;
    struct Proj *prev;
    struct Proj *next;
    u8 pad6C[4];
    s16 f70;
    s16 f72;
} Proj;

typedef struct WeaponDef {
    u16 f0;
    u16 f2;
    u8 pad[0x30];
} WeaponDef;

extern void WeaponType_OnProjectileSpawn(s32, s32);
extern void Proj_DefaultImpact(void);
extern volatile struct { s32 v; } D_8011A1D8;
extern struct { Proj *v; } D_8011A1E4;
extern struct PoolState {
    Proj *free;
    u8 pad[0x2B0];
    Proj *lists[16];
} D_8011A1E8;
extern struct { s32 v; } D_8011A1EC;
extern WeaponDef *D_8011C308;

Proj *Proj_Alloc(u8 *owner, s32 listIdx, s32 type) {
    Proj *p = 0;
    WeaponDef *def = &D_8011C308[type];
    Proj *next;
    s32 count;
    Proj **lists;

    if (D_8011A1E8.free != 0) {
        WeaponType_OnProjectileSpawn(type, 0);
        p = D_8011A1E8.free;
        next = D_8011A1E8.free->next;
        D_8011A1E8.free = next;
        if (next != 0) {
            D_8011A1E8.free->prev = 0;
        }
        p->f50 = def->f2;
        p->f52 = def->f0;
        p->type = type;
        p->prev = 0;
        p->next = D_8011A1E4.v;
        p->f58 = 0;
        p->life = 2000;
        if (D_8011A1EC.v != 0) {
            D_8011A1E4.v->prev = p;
        }
        D_8011A1E4.v = p;
        count = D_8011A1EC.v + 1;
        D_8011A1EC.v = count;
        if (D_8011A1D8.v < count) {
            D_8011A1D8.v = count;
        }
        lists = D_8011A1E8.lists;
        p->list2 = listIdx;
        p->list = listIdx;
        p->listPrev = 0;
        p->listNext = lists[listIdx];
        if (lists[listIdx] != 0) {
            lists[listIdx]->listPrev = p;
        }
        lists[listIdx] = p;
        p->owner = owner;
        if (owner != 0 && *(u8 **)(owner + 0x1C) != 0) {
            p->ship = *(u8 **)(owner + 0x1C);
            p->shipIdx = *(s16 *)(*(u8 **)(owner + 0x1C) + 0x164);
        } else {
            p->ship = 0;
        }
        p->impact = Proj_DefaultImpact;
        p->f58 = 0;
        p->active = 1;
        p->f72 = 0;
        p->f70 = 0;
    }
    return p;
}
