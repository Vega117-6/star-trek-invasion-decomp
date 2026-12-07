/** Beam_Alloc @ 0x800E55B4 (GAME.OVL) [confirmed]
 * For types 1..2 first kills the beams of the same owner, takes a node from free list 8011E468, puts it at the
 * head of the active list and of the per-type list 8011E514+type*4, writes +0 and +4 type, +8=0x220, +0xC weapon
 * index (table 8011C308 stride 0x34, +0x10/+0x12 from its two shorts), +0x14 owner, +0xD0=0x404040,
 * +0xD4=0x1000, calls WeaponType_OnProjectileSpawn.
 */
#include "common.h"

typedef struct Beam Beam;
struct Beam {
    s32 active;
    s32 owner;
    s32 flags;
    s32 weapon;
    u16 f10;
    u16 f12;
    s32 f14;
    u8 pad18[0x78];
    s32 f90;
    u8 pad94[8];
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    u8 padAC[0x24];
    s32 fD0;
    s32 fD4;
    s32 fD8;
    s32 fDC;
    s32 fE0;
    s32 fE4;
    Beam *listPrev;
    Beam *listNext;
    Beam *prev;
    Beam *next;
};
typedef struct { u16 a; u16 b; u8 pad[0x30]; } BeamDef;
void Beam_KillByOwner(s32, s32);
void WeaponType_OnProjectileSpawn(s32, s32);
extern s32 D_80118884;
extern BeamDef *D_8011C308;
extern struct { Beam *v; } D_8011E464;
extern struct BeamPool {
    Beam *free;
    u8 pad[0xA8];
    Beam *lists[8];
} D_8011E468;
extern struct { s32 v; } D_8011E46C;

Beam *Beam_Alloc(s32 ship, s32 listIdx, s32 type) {
    Beam *b;
    BeamDef *def;
    Beam *next;
    Beam **lists;

    def = &D_8011C308[type];
    if (listIdx < 3) {
        if (listIdx > 0) {
            Beam_KillByOwner(ship, listIdx);
        }
    }
    b = 0;
    if (D_8011E468.free != 0) {
        WeaponType_OnProjectileSpawn(type, 0);
        b = D_8011E468.free;
        next = D_8011E468.free->next;
        D_8011E468.free = next;
        if (next != 0) {
            D_8011E468.free->prev = 0;
        }
        b->prev = 0;
        b->next = D_8011E464.v;
        if (D_8011E46C.v != 0) {
            D_8011E464.v->prev = b;
        }
        D_8011E464.v = b;
        D_8011E46C.v++;
        lists = D_8011E468.lists;
        b->owner = listIdx;
        b->active = listIdx;
        b->fD8 = 0;
        b->fDC = 0;
        b->listPrev = 0;
        b->listNext = lists[listIdx];
        if (lists[listIdx] != 0) {
            lists[listIdx]->listPrev = b;
        }
        lists[listIdx] = b;
        b->f10 = def->b;
        b->f12 = def->a;
        b->flags = 0x220;
        b->weapon = type;
        b->f14 = ship;
        b->f90 = 0;
        b->fA8 = 0;
        b->f9C = 0;
        b->fA0 = 0;
        b->fA4 = 0;
        b->fD4 = 0x1000;
        b->fD0 = 0x404040;
        b->fE0 = 0;
        b->fE4 = 0;
    }
    D_80118884 = 1;
    return b;
}
