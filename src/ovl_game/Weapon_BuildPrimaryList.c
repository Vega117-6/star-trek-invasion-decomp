#include "common.h"
/** Weapon_BuildPrimaryList @ 0x8007C24C (GAME.OVL) [confirmed]
 * For each bit of the weapon flags fills a slot with callback and name: strings TYPE-10 PHASER, TYPE-9 PHASER,
 * POLARON BEAM, DISRUPTOR, PRESSOR BEAM...
 */

typedef struct WeaponSlot {
    void *fire;
    s32 ammo;
    s32 type;
    s16 pad0C;
    s16 group;
    s16 id;
    u16 chargeMax;
    s16 chargeRate;
    s16 pad16;
    void *tick;
    void *chargedFire;
} WeaponSlot;

typedef struct MaskSet {
    s32 a;
    s32 pad[3];
    s32 b;
    s32 pad2[3];
    s32 c;
} MaskSet;

typedef struct Owner {
    u8 pad[0x24];
    s32 mask;
    MaskSet *sets;
} Owner;

typedef struct Loadout {
    u8 pad[0x84];
    s32 owned;
    s16 count;
} Loadout;

extern u8 D_8004F4D4[];
extern s32 D_8004F6F8[];

extern s32 D_8011AC18, D_8011AC1C, D_8011AC20;
extern u8 *D_8011C308;
extern void WeaponCharge_TickPrimary(), Weapon_FireChargedEnhancedPolaron(), Weapon_FireChargedPlasmaBurst();
extern void Weapon_FireChargedPolaronBeam(), Weapon_FireChargedPressorBeam(), Weapon_FireChargedPulseDisruptor();
extern void Weapon_FireChargedPulsePhaser(), Weapon_FireChargedType10Phaser(), Weapon_FireCompressionPhaser();
extern void Weapon_FireProjectilePrimary(), Weapon_FireType9Phaser();
extern void Weapon_ComputeGroupMaskFlags(u8 id, MaskSet *sets);

void Weapon_BuildPrimaryList(Owner *owner, WeaponSlot *list, s32 want, Loadout *lo) {
    s32 n;
    WeaponSlot *s;
    WeaponSlot *p;
    WeaponSlot *s2; WeaponSlot *s3; WeaponSlot *s4; WeaponSlot *s5; WeaponSlot *s6; WeaponSlot *s7; WeaponSlot *s8; WeaponSlot *s9; WeaponSlot *s10; WeaponSlot *s11; WeaponSlot *s12; WeaponSlot *s13;
    s32 i;
    s32 owned;

    owned = lo->owned;
    if ((owned | want) != owned) {
        n = 0;
        if (want & 4) {
            lo->owned = owned | 4;
            list->fire = Weapon_FireProjectilePrimary;
            list->ammo = D_8004F6F8[2];
            list->type = 2;
            list->id = 0xE8;
            list->tick = WeaponCharge_TickPrimary;
            list->chargedFire = Weapon_FireChargedType10Phaser;
            list->chargeRate = *(u16 *)(D_8011C308 + 0x74) * 30;
            n = 1;
            list->chargeMax = *(u16 *)(D_8011C308 + 0x7E);
        }
        if (want & 2) {
            s2 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 2;
            s2->fire = Weapon_FireType9Phaser;
            s2->ammo = D_8004F6F8[1];
            n++;
            s2->type = 1;
            s2->id = 0xE6;
        }
        if (want & 8) {
            s3 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 8;
            s3->fire = Weapon_FireCompressionPhaser;
            s3->ammo = D_8004F6F8[3];
            n++;
            s3->type = 3;
            s3->id = 0xE7;
        }
        if (want & 0x10) {
            s4 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x10;
            s4->fire = Weapon_FireProjectilePrimary;
            s4->ammo = D_8004F6F8[4];
            s4->type = 4;
            s4->id = 0xE9;
            s4->tick = WeaponCharge_TickPrimary;
            s4->chargedFire = Weapon_FireChargedPulsePhaser;
            s4->chargeRate = *(u16 *)(D_8011C308 + 0xDC) * 30;
            n++;
            s4->chargeMax = *(u16 *)(D_8011C308 + 0xE6);
        }
        if (want & 0x20) {
            s5 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x20;
            s5->fire = Weapon_FireProjectilePrimary;
            s5->ammo = D_8004F6F8[5];
            n++;
            s5->type = 5;
            s5->id = 0xEA;
        }
        if (want & 0x40) {
            s6 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x40;
            s6->fire = Weapon_FireProjectilePrimary;
            s6->ammo = D_8004F6F8[6];
            s6->type = 6;
            s6->id = 0xEB;
            s6->tick = WeaponCharge_TickPrimary;
            s6->chargedFire = Weapon_FireChargedPolaronBeam;
            s6->chargeRate = *(u16 *)(D_8011C308 + 0x144) * 30;
            n++;
            s6->chargeMax = *(u16 *)(D_8011C308 + 0x14E);
        }
        if (want & 0x80) {
            s7 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x80;
            s7->fire = Weapon_FireProjectilePrimary;
            s7->ammo = D_8004F6F8[7];
            n++;
            s7->type = 7;
            s7->id = 0xEC;
        }
        if (want & 0x100) {
            s8 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x100;
            s8->fire = Weapon_FireProjectilePrimary;
            s8->ammo = D_8004F6F8[8];
            s8->type = 8;
            s8->id = 0xED;
            s8->tick = WeaponCharge_TickPrimary;
            s8->chargedFire = Weapon_FireChargedEnhancedPolaron;
            s8->chargeRate = *(u16 *)(D_8011C308 + 0x1AC) * 30;
            n++;
            s8->chargeMax = *(u16 *)(D_8011C308 + 0x1B6);
        }
        if (want & 0x200) {
            s9 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x200;
            s9->fire = Weapon_FireProjectilePrimary;
            s9->ammo = D_8004F6F8[9];
            n++;
            s9->type = 9;
            s9->id = 0xEE;
        }
        if (want & 0x400) {
            s10 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x400;
            s10->fire = Weapon_FireProjectilePrimary;
            s10->ammo = D_8004F6F8[10];
            s10->type = 10;
            s10->id = 0xEF;
            s10->tick = WeaponCharge_TickPrimary;
            s10->chargedFire = Weapon_FireChargedPulseDisruptor;
            s10->chargeRate = *(u16 *)(D_8011C308 + 0x214) * 30;
            n++;
            s10->chargeMax = *(u16 *)(D_8011C308 + 0x21E);
        }
        if (want & 0x800) {
            s11 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x800;
            s11->fire = Weapon_FireProjectilePrimary;
            s11->ammo = D_8004F6F8[11];
            n++;
            s11->type = 11;
            s11->id = 0xF0;
        }
        if (want & 0x1000) {
            s12 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 0x1000;
            s12->fire = Weapon_FireProjectilePrimary;
            s12->ammo = D_8004F6F8[12];
            s12->type = 12;
            s12->id = 0xF5;
            s12->tick = WeaponCharge_TickPrimary;
            s12->chargedFire = Weapon_FireChargedPlasmaBurst;
            s12->chargeRate = *(u16 *)(D_8011C308 + 0x27C) * 30;
            n++;
            s12->chargeMax = *(u16 *)(D_8011C308 + 0x286);
        }
        if (want & 1) {
            s13 = (WeaponSlot *)((n << 5) + (s32)list);
            lo->owned |= 1;
            s13->fire = Weapon_FireProjectilePrimary;
            s13->ammo = D_8004F6F8[0];
            s13->id = 0xE5;
            s13->tick = WeaponCharge_TickPrimary;
            s13->type = 0;
            s13->chargedFire = Weapon_FireChargedPressorBeam;
            s13->chargeRate = *(u16 *)(D_8011C308 + 0xC) * 30;
            n++;
            s13->chargeMax = *(u16 *)(D_8011C308 + 0x16);
        }
        lo->count += n;
        if (owner != 0) {
            for (i = 0; i < lo->count; i++) {
                list[i].group = D_8004F4D4[list[i].type];
                if (!((1 << list[i].type) & owner->mask)) {
                    Weapon_ComputeGroupMaskFlags(list[i].group, owner->sets);
                    if (D_8011AC18 != 0) {
                        owner->sets->a |= 1 << list[i].type;
                    } else {
                        owner->sets->a &= ~(1 << list[i].type);
                    }
                    if (D_8011AC1C != 0) {
                        owner->sets->b |= 1 << list[i].type;
                    } else {
                        owner->sets->b &= ~(1 << list[i].type);
                    }
                    if (D_8011AC20 != 0) {
                        owner->sets->c |= 1 << list[i].type;
                    } else {
                        owner->sets->c &= ~(1 << list[i].type);
                    }
                }
            }
        }
    }
}
