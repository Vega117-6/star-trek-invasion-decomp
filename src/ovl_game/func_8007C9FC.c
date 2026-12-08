#include "common.h"
/** Weapon_BuildSecondaryList @ 0x8007C9FC (GAME.OVL) [confirmed]
 * Fills the secondary slots 8011ac28 with name and ammo: strings PHOTON TORPEDOES, QUANTUM TORPEDOES, GRAVITIC
 * MINES, TRACTOR BEAM, CLOAKING DEVICE...
 */

typedef struct {
    void *fire;          /* 0x00 */
    s32 name;            /* 0x04 */
    s32 type;            /* 0x08 */
    s32 flags;           /* 0x0C */
    u16 ammo;            /* 0x10 */
    u16 pad12;
    u16 pad14;
    s16 icon;            /* 0x16 */
    s16 sound;           /* 0x18 */
    u16 pad1A;
    s16 charge;          /* 0x1C */
    u16 pad1E;
    void *tick;          /* 0x20 */
    void *chargedFire;   /* 0x24 */
    u16 pad28;
    u16 field2A;         /* 0x2A */
} WeaponSlot;

typedef struct {
    u8 pad0[8];
    u16 ammo;            /* 0x08 */
    u16 padA;
    u16 chargeTime;      /* 0x0C */
    u16 padE[4];
    u16 field16;         /* 0x16 */
    u8 pad18[0x1C];
} WeaponDef;

typedef struct {
    u8 pad0[0x84];
    s32 weaponMask;      /* 0x84 */
    u8 pad88[4];
    s16 slotCount;       /* 0x8C */
} Ship;

typedef struct {
    u8 pad0[0x24];
    s32 mask;            /* 0x24 */
    s32 *groups;         /* 0x28 */
} WeaponOwner;

void Weapon_ComputeGroupMaskFlags(s32, s32 *);
void Callback_Nop();
void WeaponCharge_TickSecondary();
void Weapon_DeployDecoy();
void Weapon_DeployGraviticMine();
void Weapon_DeployTorpedo();
void Weapon_DeployTrilithiumMine();
void Weapon_FireAllHardpoints();
void Weapon_FireChargedGraviticMines();
void Weapon_FireChargedPhotonicMissile();
void Weapon_FireChargedTrilithiumMines();
void Weapon_FirePhotonTorpedo();
void Weapon_FireQuantumTorpedo();
void Weapon_FireStunWeapon();
void Weapon_FireTractorBeam();
void Weapon_ToggleCloak();
void Weapon_TryFire();

extern u8 D_8004F4D4[];
extern s32 D_8004F6F8[];
extern struct { u16 v; } D_80058E02;
extern s32 D_8005BCF8;
extern Ship D_8005BDA8;
extern s32 D_8011AC18;
extern s32 D_8011AC1C;
extern s32 D_8011AC20;
extern WeaponSlot D_8011AC28[2][15];
extern WeaponDef *D_8011C308;
extern s16 D_8011DAF6[];

void Weapon_BuildSecondaryList(WeaponOwner *owner, WeaponSlot *slots, s32 mask, Ship *ship) {
    s32 shipMask;
    WeaponSlot *slot;
    s32 i;
    s32 n;
    s32 side;
    WeaponSlot *bank;
    s32 j;
    s32 bit;

    if (D_8005BCF8 == 0xEF) {
        mask &= 0xF7FFFFFF;
    }
    shipMask = ship->weaponMask;
    if ((shipMask | mask) == shipMask) {
        side = ship != &D_8005BDA8;
        bank = D_8011AC28[side];
        for (i = 0; i < ship->slotCount; i++, bank++) {
            if ((1 << bank->type) & mask) {
                if (D_8011DAF6[0] != 0) {
                    bank->ammo++;
                } else {
                    bank->ammo += D_8011C308[bank->type].ammo;
                }
            }
        }
    } else {
    n = 0;
    if (mask & 0x4000) {
        ship->weaponMask = shipMask | 0x4000;
        slots[0].fire = Weapon_FirePhotonTorpedo;
        slots[0].name = D_8004F6F8[14];
        slots[0].type = 0xE;
        n = 1;
        slots[0].ammo = D_8011C308[14].ammo;
        slots[0].sound = 0xF6;
    }
    bit = 0x8000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireQuantumTorpedo;
        slots[n].name = D_8004F6F8[15];
        slots[n].type = 0xF;
        slots[n].ammo = D_8011C308[15].ammo;
        slots[n].sound = 0xF7;
        n++;
    }
    bit = 0x20000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_DeployGraviticMine;
        slots[n].name = D_8004F6F8[17];
        slots[n].type = 0x11;
        slots[n].ammo = D_8011C308[17].ammo;
        slots[n].sound = 0xFB;
        slots[n].tick = WeaponCharge_TickSecondary;
        slots[n].chargedFire = Weapon_FireChargedGraviticMines;
        slots[n].charge = D_8011C308[17].chargeTime * 30;
        slots[n].field2A = D_8011C308[17].field16;
        n++;
    }
    bit = 0x10000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireAllHardpoints;
        slots[n].name = D_8004F6F8[16];
        slots[n].type = 0x10;
        slots[n].ammo = D_8011C308[16].ammo;
        slots[n].sound = 0xF8;
        slots[n].tick = WeaponCharge_TickSecondary;
        slots[n].chargedFire = Weapon_FireChargedPhotonicMissile;
        slots[n].charge = D_8011C308[16].chargeTime * 30;
        slots[n].field2A = D_8011C308[16].field16;
        n++;
    }
    bit = 0x40000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireAllHardpoints;
        slots[n].name = D_8004F6F8[18];
        slots[n].type = 0x12;
        slots[n].ammo = D_8011C308[18].ammo;
        slots[n].sound = 0xF9;
        n++;
    }
    bit = 0x80000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_TryFire;
        slots[n].name = D_8004F6F8[19];
        slots[n].type = 0x13;
        slots[n].ammo = D_8011C308[19].ammo;
        slots[n].sound = 0xFA;
        n++;
    }
    bit = 0x100000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_DeployTrilithiumMine;
        slots[n].name = D_8004F6F8[20];
        slots[n].type = 0x14;
        slots[n].ammo = D_8011C308[20].ammo;
        slots[n].sound = 0xFE;
        slots[n].tick = WeaponCharge_TickSecondary;
        slots[n].chargedFire = Weapon_FireChargedTrilithiumMines;
        slots[n].charge = D_8011C308[20].chargeTime * 30;
        slots[n].field2A = D_8011C308[20].field16;
        n++;
    }
    bit = 0x200000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireAllHardpoints;
        slots[n].name = D_8004F6F8[21];
        slots[n].type = 0x15;
        slots[n].ammo = D_8011C308[21].ammo;
        slots[n].sound = 0xFC;
        n++;
    }
    bit = 0x2000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireTractorBeam;
        slots[n].name = D_8004F6F8[13];
        slots[n].type = 0xD;
        slots[n].sound = 0xFD;
        slots[n].flags |= 1;
        n++;
    }
    bit = 0x2000000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_FireStunWeapon;
        slots[n].name = D_8004F6F8[26];
        slots[n].type = 0x19;
        slots[n].ammo = D_8011C308[25].ammo;
        slots[n].sound = 0xF4;
        n++;
    }
    bit = 0x4000000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_DeployDecoy;
        slots[n].name = D_8004F6F8[25];
        slots[n].type = 0x1A;
        slots[n].ammo = D_8011C308[26].ammo;
        slots[n].sound = 0xF3;
        n++;
    }
    bit = 0x8000000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Weapon_ToggleCloak;
        slots[n].name = D_8004F6F8[27];
        slots[n].type = 0x1B;
        if (D_8011DAF6[0] != 0) {
            slots[n].ammo = 1;
        } else {
            slots[n].flags |= 1;
        }
        slots[n].sound = 0xFF;
        n++;
    }
    bit = 0x40000000;
    if (mask & bit) {
        ship->weaponMask |= bit;
                slots[n].fire = Callback_Nop;
        slots[n].name = D_8004F6F8[30];
        slots[n].type = 0x1E;
        slots[n].sound = 0x101;
        slots[n].ammo = D_80058E02.v;
        slots[n].field2A = 0xFF00;
        slots[n].tick = WeaponCharge_TickSecondary;
        slots[n].chargedFire = Weapon_DeployTorpedo;
        slots[n].charge = D_8011C308[20].chargeTime * 30;
        slots[n].flags |= 2;
        n++;
    }
    ship->slotCount += n;
    if (owner != 0) {
        for (j = 0; j < ship->slotCount; j++) {
            slots[j].icon = D_8004F4D4[slots[j].type];
            if (!((1 << slots[j].type) & owner->mask)) {
                Weapon_ComputeGroupMaskFlags(slots[j].icon, owner->groups);
                if (D_8011AC18 != 0) {
                    owner->groups[0] |= 1 << slots[j].type;
                } else {
                    owner->groups[0] &= ~(1 << slots[j].type);
                }
                if (D_8011AC1C != 0) {
                    owner->groups[4] |= 1 << slots[j].type;
                } else {
                    owner->groups[4] &= ~(1 << slots[j].type);
                }
                if (D_8011AC20 != 0) {
                    owner->groups[8] |= 1 << slots[j].type;
                } else {
                    owner->groups[8] &= ~(1 << slots[j].type);
                }
            }
        }
    }
    }
}
