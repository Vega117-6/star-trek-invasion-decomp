#include "common.h"
/** Cheat_OnAllWeapons @ 0x800C2100 (GAME.OVL) [confirmed]
 * Entry 'All Weapons' (index 0x35) of the cheat table 0x80116de0: rebuilds the slots with Weapon_ClearSlots,
 * Weapon_BuildPrimaryList, Weapon_BuildSecondaryList and Weapon_ApplyFireRates.
 */

typedef struct Hdr { u8 pad[8]; u32 flags; } Hdr;
typedef struct ShipDef { u8 pad[0x50]; struct { u8 pad[0x1A]; u8 type; } *def; } ShipDef;
typedef struct Player { ShipDef *ship; } Player;

extern s32 D_8004F904;
extern s32 D_8004F908;
extern s16 D_80058DCA;
extern s16 D_80059046;
extern s16 D_8005BD94;
extern s32 D_8005BD9C;
extern s32 D_8005BDA0;
extern s32 D_8005BE2C;
extern s32 D_8005BFEC;
extern u8 D_8005BDA8[];
extern Player *D_80115ED4;
extern Player *D_80115ED8;
extern s16 D_8011A188;
extern s16 D_8011A18A;
extern u8 D_8011A5E0[];
extern u8 D_8011AC28[];
extern Hdr *D_8011D8C0;
extern u8 *D_8011C2FC;

void Weapon_ClearSlots(s32);
void Weapon_BuildPrimaryList(void *, void *, s32, void *);
void Weapon_BuildSecondaryList(void *, void *, s32, void *);
void Weapon_ApplyFireRates(s32);
void Text_Draw(s32, s32, s32);

void Cheat_OnAllWeapons(s32 arg0, s32 arg1) {
    s32 m[2];
    s32 text;

    if (arg1 != 0 && (D_8011D8C0->flags & 0x4000)) {
        if (D_8005BD94 != 0) {
            if (D_80059046 == 0) {
                Weapon_ClearSlots(0);
                m[0] = D_8005BD9C;
                if (D_80058DCA == 2) {
                    Weapon_ClearSlots(1);
                    m[1] = D_8005BDA0;
                }
            }
            D_8005BD94 = 0;
        } else {
            if (D_80059046 == 0) {
                D_8005BD9C = D_8005BE2C;
                Weapon_ClearSlots(0);
                m[0] = -1;
                if (D_8011A188 == 0) {
                    m[0] = 0xFFFDFFFF;
                }
                if (D_8011A18A == 0) {
                    m[0] &= 0xFFEFFFFF;
                }
                if (D_80058DCA == 2) {
                    D_8005BDA0 = D_8005BFEC;
                    Weapon_ClearSlots(1);
                    m[1] = m[0];
                }
            }
            D_8005BD94 = 1;
        }
        if (D_80059046 == 0) {
            Weapon_BuildPrimaryList(D_8011C2FC + D_80115ED4->ship->def->type * 0x44, D_8011A5E0, m[0], D_8005BDA8);
            Weapon_BuildSecondaryList(D_8011C2FC + D_80115ED4->ship->def->type * 0x44, D_8011AC28, m[0], D_8005BDA8);
            Weapon_ApplyFireRates(0);
            if (D_80058DCA == 2) {
                Weapon_BuildPrimaryList(D_8011C2FC + D_80115ED8->ship->def->type * 0x44, D_8011A5E0 + 0x1E0, m[1], D_8005BDA8 + 0x1C0);
                Weapon_BuildSecondaryList(D_8011C2FC + D_80115ED8->ship->def->type * 0x44, D_8011AC28 + 0x294, m[1], D_8005BDA8 + 0x1C0);
                Weapon_ApplyFireRates(1);
            }
        }
    }
    if (D_8005BD94 != 0) {
        text = D_8004F904;
    } else {
        text = D_8004F908;
    }
    Text_Draw(text, 0x168, arg0);
}
