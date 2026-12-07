/** Trail_Spawn @ 0x800D7FD4 (GAME.OVL) [confirmed]
 * Searches from the circular index g8011e0e4 for the first entry with +0==0 (reserved ones from AllocUnowned are
 * skipped); if it still has flag 1 it detaches it from the old owner with Trail_Detach (reuse/eviction), then
 * +4=owner(param_1), length +0x18=0, head +0x1a=0, flag +0x28=0x59 (1 active|8 head quad|0x10 head flare|0x40
 * points with velocity), copies 4 owner words +0x2c..0x38 into trail+8..0x14 (origin), +0x1c=param_2 (target
 * color). Per projectile type (param_1+1) head/tail width +0x2c/+0x30 and sprite +0x2a: 6 and 0x10 without bit 8
 * of projectile+0x10: 1000000/1000000 sprite 0; 0x10 with bit 8: 1500000/1000000 sprite 0; 0x12 and 0x13:
 * 1500000/0 flag|4; 0x15: 2000000/500000 sprite 1; default: 700000/0 flag|4. Callers:
 * Projectile_SpawnFromHardpoint, Weapon_FireChargedPhotonicMissile, Weapon_OnWarheadHitSplit,
 * Weapon_SplitClusterMissile.
 */
#include "common.h"

typedef struct {
    s32 x, y, z, w;
} Vec4;

typedef struct {
    u8 unk0;
    u8 type;
    u8 pad2[6];
    u16 flags;
    u8 padA[0x22];
    Vec4 pos;
} Obj;

typedef struct {
    s16 active;
    s16 pad2;
    Obj *owner;
    Vec4 pos;
    s16 unk18;
    s16 unk1A;
    s32 unk1C;
    u8 pad20[8];
    u16 flags;
    s16 unk2A;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0xB4];
} Trail;

extern s32 D_8011E0E4;
extern Trail *D_8011E0F4;

void Trail_Detach(Trail *t);

Trail *Trail_Spawn(Obj *obj, s32 arg1)
{
    Trail *t = &D_8011E0F4[D_8011E0E4];

    while (t->active != 0) {
        D_8011E0E4 = (D_8011E0E4 + 1) % 30;
        t = &D_8011E0F4[D_8011E0E4];
    }
    if (t->flags & 1) {
        Trail_Detach(t);
    }
    D_8011E0E4 = (D_8011E0E4 + 1) % 30;
    t->owner = obj;
    t->unk18 = 0;
    t->unk1A = 0;
    t->flags = 0x59;
    t->pos = obj->pos;
    t->unk1C = arg1;
    switch (obj->type) {
    case 16:
        if (obj->flags & 8) {
            t->unk2A = 0;
            t->unk2C = 0x16E360;
            t->unk30 = 0xF4240;
        } else {
            t->unk2A = 0;
            t->unk2C = 0xF4240;
            t->unk30 = 0xF4240;
        }
        break;
    case 21:
        t->unk2A = 1;
        t->unk2C = 0x1E8480;
        t->unk30 = 0x7A120;
        break;
    case 18:
    case 19:
        t->unk2A = 0;
        t->unk2C = 0x16E360;
        t->unk30 = 0;
        t->flags |= 4;
        break;
    case 6:
        t->unk2A = 0;
        t->unk2C = 0xF4240;
        t->unk30 = 0xF4240;
        break;
    case 24:
    default:
        t->unk2A = 0;
        t->unk2C = 0xAAE60;
        t->unk30 = 0;
        t->flags |= 4;
        break;
    }
    return t;
}
